"""Build a Lully story: script.txt -> narrated MP3 + story.json with the time of every word.

  python tools/build_story.py stories/hazel-lantern [--voice af_heart] [--speed 0.9]

Needs: kokoro (open-source AI voice, Apache 2.0: no fees or royalties), soundfile, numpy, ffmpeg on the PATH.
The light cues stay in the script; the app turns them into exact times using the word timings written here,
so re-recording the narration (or a parent's own recording) re-times every cue automatically.
"""
import json, re, subprocess, sys, argparse, os
import numpy as np

SR = 24000
CUE = re.compile(r"\[[^\]]*\]")


def read_script(path):
    head, body, in_body = {}, [], False
    for line in open(path, encoding="utf-8").read().splitlines():
        if line.startswith("#"):
            continue
        m = re.match(r"^(\w+):\s*(.*)$", line)
        if not in_body and m:
            head[m.group(1)] = m.group(2).strip()
            continue
        if line.strip():
            in_body = True
        body.append(line)
    paras = [p.strip() for p in re.split(r"\n\s*\n", "\n".join(body)) if p.strip()]
    return head, paras


def letters(s):
    return re.sub(r"[^a-z0-9]", "", s.lower())


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("folder")
    ap.add_argument("--voice", default="af_heart")
    ap.add_argument("--speed", type=float, default=0.9)
    ap.add_argument("--gap", type=float, default=0.75, help="seconds of quiet between paragraphs")
    ap.add_argument("--id", default="ai")
    ap.add_argument("--label", default="Lully narrator (AI)")
    a = ap.parse_args()

    from kokoro import KPipeline
    pipe = KPipeline(lang_code="a")
    head, paras = read_script(os.path.join(a.folder, "script.txt"))
    story_id = os.path.basename(os.path.normpath(a.folder))

    audio = [np.zeros(int(SR * 0.4), dtype=np.float32)]
    t0 = 0.4
    words_out = []
    for p in paras:
        spoken = re.sub(r"\s+", " ", CUE.sub(" ", p)).strip()
        script_words = spoken.split(" ")
        toks = []        # (letters, start, end) for every spoken token, in seconds from the start of the file
        chunk_start = t0
        for res in pipe(spoken, voice=a.voice, speed=a.speed, split_pattern=None):
            au = res.audio.numpy() if hasattr(res.audio, "numpy") else np.asarray(res.audio)
            for tk in res.tokens or []:
                L = letters(tk.text)
                if L and tk.start_ts is not None:
                    toks.append((L, chunk_start + tk.start_ts, chunk_start + (tk.end_ts or tk.start_ts)))
            audio.append(au.astype(np.float32))
            chunk_start += len(au) / SR
        # walk the letters of the script and of the voice together, so each script word gets the time of its first
        # and last letter, even when the voice splits or joins words differently ("o'clock", numbers...)
        tl = [(c, s, e) for (L, s, e) in toks for c in L]
        k = 0
        for w in script_words:
            Lw = letters(w)
            if not Lw:
                words_out.append(None)
                continue
            if k < len(tl) and tl[k][0] == Lw[0]:
                st = tl[k][1]
                k2 = min(len(tl) - 1, k + len(Lw) - 1)
                en = tl[k2][2]
                k = k2 + 1
                words_out.append([round(st, 3), round(max(en, st + .05), 3)])
            else:
                words_out.append(None)   # filled in below
        t0 = chunk_start + a.gap
        audio.append(np.zeros(int(SR * a.gap), dtype=np.float32))

    # fill any word the aligner could not place by spacing it evenly between its neighbours
    n = len(words_out)
    missing = sum(1 for w in words_out if w is None)
    for i in range(n):
        if words_out[i] is None:
            j = i
            while j < n and words_out[j] is None:
                j += 1
            prev = words_out[i - 1][1] if i > 0 and words_out[i - 1] else 0.4
            nxt = words_out[j][0] if j < n else prev + .4 * (j - i)
            step = (nxt - prev) / (j - i + 1)
            for q in range(i, j):
                s = prev + step * (q - i + .5)
                words_out[q] = [round(s, 3), round(s + step * .8, 3)]

    wav = np.concatenate(audio)
    tmp = os.path.join(a.folder, "_narr.wav")
    import soundfile as sf
    sf.write(tmp, wav, SR)
    mp3 = os.path.join(a.folder, a.id + ".mp3")
    subprocess.run(["ffmpeg", "-y", "-loglevel", "error", "-i", tmp, "-ac", "1", "-b:a", "64k", mp3], check=True)
    os.remove(tmp)
    dur = round(len(wav) / SR, 2)

    out_path = os.path.join(a.folder, "story.json")
    story = json.load(open(out_path)) if os.path.exists(out_path) else {}
    story.update({"id": story_id, "slot": int(head.get("slot", 1)), "title": head.get("title", story_id),
                  "author": head.get("author", ""), "paras": paras})
    narr = [x for x in story.get("narrations", []) if x.get("id") != a.id]
    narr.insert(0, {"id": a.id, "label": a.label, "voice": a.voice, "speed": a.speed,
                    "url": "stories/%s/%s.mp3" % (story_id, a.id), "dur": dur, "words": words_out})
    story["narrations"] = narr
    json.dump(story, open(out_path, "w"), separators=(",", ":"))
    print("%s: %d words, %.1f s of narration, %d words placed by estimate" % (story_id, n, dur, missing))


if __name__ == "__main__":
    main()
