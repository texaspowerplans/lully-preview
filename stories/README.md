# Lully stories

Each story lives in its own folder:

- `script.txt` is the story text with the light cues written into it. This is the file to edit. The notes at the top explain the cues.
- `ai.mp3` is the AI narrator's reading. It's made by `tools/build_story.py` with Kokoro, an open-source voice (Apache 2.0, so there are no fees or royalties).
- `story.json` is what the app loads: the paragraphs with their cues, plus each narration's start and end time for every word.

`index.json` lists the stories the app shows.

## Add or change a story

1. Write or edit `stories/<id>/script.txt`. Give each story its own `slot:` number, from 1 to 15.
2. Run `python tools/build_story.py stories/<id>`. This needs Python 3.12 with `kokoro`, `soundfile` and ffmpeg. Use `--voice` and `--speed` to change the narrator.
3. Add the id to `index.json` and bump `version.json`.

If you only change cues and not the words, you don't need to record again. The app reads the cues straight from the script, and the word timings stay valid. In the app, run **Load lights onto blanket** again so the blanket gets the new light track.

## Narrators

- **Lully narrator (AI)** is built here with Kokoro.
- **A parent's voice** is recorded in the app (Stories → 🎙 Record your voice), one sentence at a time. The recording stays on that phone.
- **ElevenLabs or a hired voice actor** also works. Save the reading as `stories/<id>/<name>.mp3` and add it to `narrations` with word times. ElevenLabs' "with timestamps" output gives those times.

## How the blanket stays in step (firmware 2.2)

The phone records the story's lights once and saves them on the blanket (format LS2, one slot per story). When the story plays, the phone plays only the narrator. Its messages tell the blanket "the story is at 0:42.3 at exactly this moment (internet time)". The blanket corrects itself if it's off by more than about 45 ms. If messages stop arriving, the blanket keeps going on its own clock.
