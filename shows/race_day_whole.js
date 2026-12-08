// Lully test show: "Race Day: whole blanket" — the same story beats, but every moment reads from any part of the blanket
// (a wearer only sees a fold or a lap, from any side). Light cues written by hand for a 7:22 recording the owner plays from their own device.
// The recording itself is never stored here; the app plays the file you pick and keeps the blanket's clock in step.
// Coordinates are inches on the 50 x 60 in blanket. Colours are 0..255 RGB before the app's brightness and white limit.
(function(){
const W=50,H=60;
const hash=(a,b)=>{const x=Math.sin(a*127.1+b*311.7)*43758.5453;return x-Math.floor(x)};
const ENV="00000000000000000000hfdbfdaa1007tyulmm95ee83gvromjilpyuuqdd95suqjda6644543tf07qpr0r2kpoe96jvqoooh9ohhd974222000wtqqllk25kyumvyqprsqh7424400mqprrkrs6eog48qptppomnkvxtk06jrxq007lvhc3000bmlhmf635b875643bzwr3jukscettouc4pqj2f8000002855659owurywrvgspyt455mtk2302vumklea11000000000000000000550fga86330kckjijdlhikspqmfmjikomoooopogeeegqnnoikkginoqpopqmgfokgklkjhpqoodflmmilnfcorpmhoqpnnnnoonnpgkkkonijnqpjlrqoi9pjih7oeapplnh7nnlkb9bahdbcakgcbacpnmkkopnkdaokjhbog9frllniklnhjgeffdbbijeddgopnoomsqpnffilhhmhcjhmkhkllnrfahqmhfeflkfemelmnllmpokiijpmigllacoqlmihhlmkjjopjkidlnihhfopmkimihehmoomkfhhffgppmjdgjheehmonnolmhhkgpqmmnkifecipknmijidmmclnmlihjehrmkkmliplgmepppnjgngjmoommnppkefefkpnnlimfjipponpqojgeqlmoomjjokjjiomkjjmiciqoomhjrqnlnnmoopninihlfoppnlfogjkpoonmnokedeeipnnmfmfhipnomnpokheqfhkjjhkronjdilllioiffqqokfpqpnomnmoomooromkiksnnjhilmlecomkfiqqoicgpokijirnkhkqnnnkmgffeitopkjmhjmrpnmnihggpopmonmoojiprnnmojjghfabeijihgfhlmjhklmkijhemqkoppnmmlghhkpppmfohhmoonnllmnkknlooojmmlgcmmnjinomkccghppllfhkhioopokllnlinmkrljhnojcjnnhfknppljjllpokkelgkkqpqqnnmomllmlnnoqpqosrsqqqpppopoonlmnljjhghefegddc9a9786865520000000000000000000000004tjenp300enzume4uvvuqf4wtswxtpprqtrgd74mttrgmvpswpf7757660504mgihgoqorrdcbcsmnmmjebb60oqhk9msjimmpzncbdspmkxma746abb9lrbot2000cqqlchtf67qna750010005uxv84446ittc7kof8c99hrztnkh0wrjcab9874894026eqknknuwyrmnyrpazzyugfhxnfgnkmi0kpa07rs56elo9mk65sqsm8qcajlotxvnf0qsysoqk778sttofppqhovm7nzvgopmldf94le569cjmfcewoqpnemmuid4zuskibrtk5cog4000113987263eeic0sjoopqfwt65twvtrk403csklqn46qxvturvhkkf46affnpwwtytimnnhdijvul9afiecedghgiijihghfijgihiihigjgffhdefdeddceeebcefda99abasurijeltrqle65234apndldnlotpml9100000055fgeqvsqsmkorc779erstwwrh8rsjfkuqrvrqmsqngfhhmih74momssplcoqhiuocutr7106lkcadaexvugkijnodnutlpxiersd0npndd89nsdddmjhalbjpug7kk47nqrc7lfcmrtrmgdbtzwrsmtzyjkttqsslifjnbb6aqkm9brnh96371673029orpquprc56xpmqrqlfc99765rsj789xtqm21hmrib78aaruroxuq07uxurrrtvuluvsdca9a9pto56157754200jxtfhrxvogqusttsturwwsuguvvwvttqnuwveca87898mo7dnunnprsi6boriimmnpdquktlh988txrdpqnwmln78otiuj6kuoksud9nhohoqrpic42004100dpjlvqlo800zpigc2dsrsogqiosk3epuqqbpcrpj4aqpozrs922gpqnf4gnge0rwusvrfpqqvqnke96584687699aj97dimllnle9jnljfcrghegmnrnuxwj9auzwfbfrwtreqktzvk875fnssf9ssalopkhjooa54433gvvib98cszsl9cggdccccbdgdgeedcbgca7cecbixwb9aa8uyldfrxtnmhbkoqssqeijlmbensshgrhzwke5uurpfowqkqyfcrflhillbb9aasyusvtmlmjtvqpqnjvsojkh8qsmkhkka85aqtfglqokimgokhlrti2cdapsslnfg8auofsztoruuqlgdbcqqriponfhhussenvlhfprhdji98455847464243dhgefedgfelwztrfa738egssphlohctkga8qoytwidqtmfdmprnotaltkyqr1588mqiedvo596bhurrricpgdcmnpmrqji9kokpskfe0dmiimqnefgrlorvul0jtmsqugeorvjertmedknonmhjdbbomtuiddtrtjg3otomd12042960230lrnnnlmpni8100ttenrg35j84noppdj87trhgj60jpnnb6jpme541mromj83557a300ni3onqlptlg610ie7ifeel5c20a5300uqpruleb009fgqsrlcbd7300008csggfwu6ispqklgf19zoqnmpoeg1fjea6gpysiaig8vrsqrrvuxd9tngqjjdh9hpjigeb4104dcli88ha3cej4ge8667baa988653c65tuoi6731tmekjib000620irqqsroi500q569b8il5lwqcbcmmcqpsqg0a47lgik30hpmigegljccfspp29j59jh0kig39hkhog128mpmied8444bhllolhxqd7fqsrqkoqg27jneb8962004576c4010iuiape88ffvspg44kog6agfeul212glop0mpo9hk365103nmeioa000dlpj60hqpb6e1lrp52ltrkjb400027lmqkqtoolprld71067bg894momh28rtunjoppwspkfdcfwwps20nieb7543aa8g0qspdrsvqvql800lgkimjko6ntqd4nrjehfb8luyg1ipe04b00000qtsp45lh30lrmb3ktsngemi7d9hlj000000000bfgpwtusnljhfefhiicafpstttrpnmmljklmliiijgdf89000bb3hyztwn0uzr0dpvqonpwvnwtqwxvnvvvlkf9vrsshvtqrrcrph80bhffnzxtuyooowttukeiihldbfrrtrsc5trmrupwsimmsrikvsspvsga5snnlkhbclmla00tqokrwttutuywsrsstsri9gntqghr7000bqropmhdab4200ophbgeoxrqpsb00000008stf28sztlbgkg0cplmtifonrxxrpjbesqqf3tsng7otpm6gilnhhmh8bvzoncsmnvsrjf0iuppn4hpmlk300031200475rq9adccknprqkbmh29oupf85i737llnoka000vsofd3005isyplfk67cuokech7ff305he0000005grrugefehizsqgkrkigjmgmo7gcfigxuprrjxp9auuzxjgbywtwqrrrponpmonlj987bujfa9a6aqrgmxurpl987lqiiiflwkkhajrrqqn79getnqgklmnnpjmswtwuphifanpddjfjhb7a8oph95kpprojfmea8dushc8geyvtn7nhdenyxnea79867b9667hmyzymihowuvoeakdhyxvtjmtvwnj998dorqowq9rqdie76uhoi8ekd577fgmsspoj88665nvlp9cewpn7stqrrnwkekwvsurnnkhto98owxnsmilqunfwpfhrrrqqf69mwjedemi9drsonmolfhebeuzzreipxrm8amnmmhuslfhfjmkkkkklmnmkmnnpsrssqrrssutssqrqqqppoooonommkllkkkkutskhhhfdhkmfchs9bcanttmtg5fqepsnggd07446eflpmlplortrtosrrbff33klnkc8630twsbgf6iuqohg7snlnmjhmnmppqnllj97ajirhiknrodahyvsrwpfqnmff7opnhc554b761c856mpdc8hkrj4jijhdjgeggfesqlie98apruqvqhaqvvtnurodhab54c764a66ccvp98gnumnuwslcc6lwpc7nqpusqmarurpnihgvqtsri2jorlc7vycrzkg2hmnppejum97pruofgjnugvpg5965utnnh8ssolwtptpgf8bamkotngltqm80ba5766cnpoomlmlmnnpqqrrsuuuuuturqrppnnnnmknnjjklklmosilkjhgdeqideb9cdpzsknttvrouqgoqptqjb5gssplrnldc857iztgswvodtjoihg7sqpnrvvvqorongjqlleb72oqnikjqrqhuvoos5dvvrl9773340d53478smdwoqvceu6kxttvsopqszpf9a9iurrswulpnjhjyxxxtmqsnjfdbpstrmuyynvupntjsqrooxwpojae96hqvbvvpprpvqn4b6ut9gurkjfgohlnrnqpcfaakppolnttmikllnoqrqsssstsstuuuuuuututqppusvuuuvtstqtqbdghgjhiijjillhihiiijjggqnfjolightupljhusgc427rvzpeordb5tsrdvoepuifnddhc5pm9iqmj1fee2qtsre0lrpi00crsruha8b830xurha0okioqvvsssqp64634bjjd63qracljqrojfb755djnoqrrsqrssttuvvxvvuvwwwvwuvuttrqqspsnmnmmomlkmkormhghhhhiiijijnwtrrpqnlhkrsprpgdrlbcbosroilonllkdiad7400iti9c10npbfkmorulkqnxnjurblsa778st4ttrqk93gmmqqm8hqofe6otttuqn5dg71upldc4cf433730gma6hfgnhnkh947gtlhispe87ngkkgg6quprtuuvqqqkd4gtpoifed8eiiglmpdjkdf8jnwtpioulg67dgeed64ekhferng9npqiastsprussqojsxpuvf9utrejhpjggusqpqiilj77kka37b547n83aeggwvmlhlibkmie7c9ljqttmi58qll9743gga675388emhjgjfhbb6588nytskd8xzwm7hmnukld88nuspgd7qfef9d966851764imiytkikjtuuq34prhjcbxvutqnnniciwrpmmoojed36408re3imnuqjig704upiiogkvrqfuwsspnnroeeelqhivwsggc98dkgitjkqrieeamovpi954bmwnus9epjnllle8eb4436443cbkyruvjihffnttk9c85269hi8krokjkyvhehgfjklrempg544purc41cbotpleeablxlceikihiiklonppppqstvvvusvvuuuutvstssrsusqqqqssqrrusrsqoopopooponononmnjljjwsnvissnooronjpkqooalmc3ddfd4cljrnqcigpfjpfiphhwknii5k90p0aai000000o207gb7lqmwuroj88imztrqjc009orprnj100220000000000hosok00000cfmr5000tnnj6000000000vl0kkfbknnuw95tw85000htk70010cd4300000frmnpqi86fqrps520gi0000000esthcrwy857fuqsod00xvvrrf00000000qtqtorxn10nih300000000jqvqptrivtsibdake3ejoxxqosuoivwnrojrihoqrhfph00iutkbc12jd2giknvtqopk8aa7wvnbnmbhtrulebch603kvro0ggyvq5wnchqzteswssmruetf510stsgda70ioohf80duqrre8204eh4000eut60104bvysrecghd78nxwtuyxjihkhbxyvhb8ic4000000001540dxsuyjoljvxqcj00kphegc77jkkqtmhlrtwpd0005suxkrua6syxpjxtre000006lpl11iih7jwxnvj532475522122425pc2ntql8choryqi006nnmrjmikef1vwuto9poag8vzz40jkdiftrt9rpn8g6vl9imzwbqzyie0rqsp93yqreuu6umqtqnh0000svo20jutwktssobslff74hortwse00jwspe000tps9dje0nkntul2036750008c975009c950107a754416cda310affghadefhf9475ba85100djg9000078cghqzqousonjg6rungefszzzqwuqj9lvyu06xsvkeblspuqjdb8rvnj6xr5eb2fzilge8ivqsssonnica734018djnqstvuuvvuuvtqprrrrurqomjllhefctvvwtsopskkkkkie200014bqw0636xqsh6nzxzztsqcdfb97001216ipujfcfsxvsmonhkyztsrsrrjipvlfusrqww8a005htyrqppjc98xqto3nzvuroxywnrml9fe9pwrqvtvtjg7prjhed70nqnj8nqlojh6xwtokjjkh304966641979hd67g8rwrrnpwlqrmnqo5749lvw5ejaftywqihgjntottrvvunkjkswuspnuturqsusnommsuqispvsqquuroqvonnrutyzxyxyvwvvwuutvstsqqnpqnwsegb316967764ernoijrpnlruj222214dpnsxtre9413bhlqn434rm6mustqkcacba3002dnrrtopsonmsrqnfvqrn34xtnnouwyi46gszuzrlpkrsststqacim876528evlfa69kkgddmiceamb2b9xrtqhf5adeehdaca6588msfdd6mrptrckkqi8ruosvljyqhoruuuwpvsrrtsi8ltepljgsqedowigg796nuy9hrkb4gcrglsja6axo967csgbcpklefkljgjjtuklkgeb8ab9bbjfkg5347mhintoupkeaaovmjpqkzwlqn65uqxojupolqrb885nkb99fyzupmlmpqrrrqqnnnnnmnrsrsstssqrrpmfcadppppphakjstikuqooexwuvxl41czxwxtgeutqjccnxussr5682326csoq00nk69cmmidejpnknjkkgfor01cafckkstpjsknqlllmnig932930psklhtxprrpjg1aksb10aunlacoyre8duksq8498kiff8a77duutbamppia9ajtonigptkcuuocctttngkcmwvrdgfgdqrsfgcppkeccgigdbdbggiqowtzzzxqkhecixzvsvuuwwsrmfmtvvuvn879twsonmljhe999c7a51hkrtb885mibcrsa5rq423poqroruqa8930287420209a687hzzyxp69quvtb89cc9cgovyvuuuwutusttqtuyuwsuxwwruutrutsrpoomlljfcb988lptrddgkvvrnighcaqxlihghjjeffda846410roj174dvonppk3prrl77sqmnf99640105kkb35hsuxqowutk16toe6789qg8501254454uzrlhuloplmalbbpu49d7eysrrme4af3butmmmsohnm6aptponi737528633888arsoqnsghtppadssbbcgstg9apvmokjf4lggnrj65dnmknkjkiwqking5tyihhcplnkbdfiojhkg89rwqmntvjfcphhlmld97gklkdesse8baisuvvislbsurrmosvrokkijiimoqrtsrppopmlqinrotpmmmiliiljkkiinjolgkkiljijiffjhhfcokqnnrsptomkfb8417mgltvtlhfhnpoptropmlssqjd5000001ttfmkinlkc57cjhuuuolkfkflp7qkooqsnfri03amfef85kg91000000pzxthcjvxvysolecywikhkkspi3vpnlmmppegyplbclnpruqmfejd00erf66kwlwrtoklolekrrqtni6oxrk9hif6eie6510aca7qysmosngghhjkillpjmmhoosvqlbdq4hxpaeivttn7dmktsnrqtuhaca78exvywxwsrk359fikkjwspkwusqgbnustgcusllkijj787747844osge0rrm3007400007nj52fyyomd006puonmvskhktsliagjiorj09x0ipsdqtnwo39uouywtv82un3f4mi20000000000157ga2fid2ikjhiejjkkhlikmrlirom68fsvymng9hqvrkkhhh73eskdagigjtmd9egaaa8664455ei928jp60d808oprpigpkautodssqlikmpsusfqupvldfchqqrroqd0gvyrtqg7knopruj0077lj9008ptkferplokq60ruffolhkikhn89gj5ehhcaomfupioytqusxrssqvthbsusliqrkf4bxssrolfgehh0001910066jrsjaee9ebqtielngefblttvtvpllvtmnnnvtsturwuvttvkgh6b900000mn20c84fojb100ruxqh209i400000digtyxige721009877011egea633aba86109jcb8737hic6957fkdda5198b7998bieb6507gh8nuwuwyuwxqqnytpwyi08ortwyspqqd09xtpjhnnf2np0gne423tnkohehsa9itpqh7eo7hi3aijma";
const envAt=t=>{const i=Math.floor(t*20);return i<0||i>=ENV.length?0:parseInt(ENV[i],36)/35};
/* ---------- helpers ---------- */
const mix=(a,b,k)=>[a[0]+(b[0]-a[0])*k,a[1]+(b[1]-a[1])*k,a[2]+(b[2]-a[2])*k];
const add=(a,b,k)=>[a[0]+b[0]*k,a[1]+b[1]*k,a[2]+b[2]*k];
const sc=(a,k)=>[a[0]*k,a[1]*k,a[2]*k];
const cl=v=>v<0?0:v>1?1:v;
const paint=(c,cc,k)=>k<=0?c:k<=1?mix(c,cc,k):add(cc,[255,255,255],Math.min(.25,(k-1)*.25));
const easeOut=k=>1-Math.pow(1-cl(k),3);
const dist=(L,x,y)=>Math.hypot(L.x-x,L.y-y);
const nz=(x,y,t)=>(Math.sin(x*.13+t*.21+Math.sin(y*.07+t*.13)*2)+Math.sin(y*.11-t*.17+Math.sin(x*.09-t*.11)*2))/2;
const C={red:[255,30,25],white:[255,245,235],pink:[255,60,170],purple:[150,40,255],teal:[0,220,200],green:[60,255,70],yellow:[255,210,20],blue:[20,90,255],orange:[255,110,10],gold:[255,180,30],cyan:[40,230,255],amber:[255,150,40],gray:[150,150,160],tan:[200,150,90],shadow:[45,0,70],goo:[90,255,40]};

/* ---------- background scenes: whole-blanket fields ---------- */
const SCENES=[
 {t:0,id:"intro",label:"Opening: warm ember glow across the blanket",sw:"#ff6a1a"},
 {t:13.6,id:"theme",label:"Theme song: team colors pulse with the beat everywhere",sw:"#ffcc22"},
 {t:51.4,id:"stadium",label:"Sunny afternoon: blue sky with warm sunlit patches drifting all over. Holds for the rest of the story",sw:"#3d8bff"}
];
function bg(id,L,t){
  const n=nz(L.x,L.y,t);
  if(id==="intro") return sc(mix([255,55,10],[255,150,30],(n+1)/2),.32+.18*(nz(L.y,L.x,t*1.7)+1)/2);
  if(id==="theme"){const P=[C.red,C.blue,C.yellow,C.teal,C.pink];
    const f=(nz(L.x*.9,L.y*.9,t*1.6)+1)/2+t*.04,idx=Math.floor(f*P.length)%P.length,e=envAt(t);return sc(P[idx],.12+.88*e*e)}
  let c=sc(mix([10,70,225],[70,150,255],(n+1)/2*.8),.62);
  const w=(nz(L.x*.55+40,L.y*.55+7,t*.45)+1)/2;   // sunlit patches, several at once, drifting slowly
  return mix(c,[255,190,80],Math.pow(cl((w-.6)/.4),1.4)*.7);
}

/* ---------- effects: every one covers the whole blanket or happens in many places at once ---------- */
const CUES=[
 {t:11.8,d:.7,type:"pulse",col:"red",label:"Catchphrase: three whole-blanket pulses (red…"},
 {t:12.4,d:.7,type:"pulse",col:"yellow",label:"…yellow…"},
 {t:13,d:.9,type:"pulse",col:"blue",label:"…blue)"},
 {t:59.5,d:5,type:"sparkle",col:["white","gold"],dens:.12,label:"Sun is shining: golden glints everywhere"},
 {t:72.8,d:5.5,type:"sparkle",col:["white","amber"],dens:.12,label:"Crowd cheering: camera-flash twinkles everywhere"},
 {t:79.6,d:21,type:"dots",n:9,col:"red",r:6,stagger:4,label:"Starting lights: red lights blink on one by one all over the blanket, and hold"},
 {t:88.6,d:1.2,type:"pulse",col:"amber",a:.45,label:"Barrier wall set down: soft amber thump through the whole blanket"},
 {t:101,d:17,type:"sparkle",col:["white"],dens:.03,fout:3,label:"Waiting for the star racer: faint twinkle everywhere"},
 {t:124.8,d:13.6,type:"tint",col:[200,215,255],a:.3,smudge:1,fout:.3,label:"Big video screen: the whole blanket takes on a dull, smudgy screen glow"},
 {t:138.2,d:3.2,type:"wave",cols:["white"],w:6,ang:.4,label:"Screen wiped clean: a bright white sweep crosses the whole blanket"},
 {t:139.5,d:21,type:"tint",col:[215,230,255],a:.42,fin:1.5,fout:2,label:"…leaving a clean, bright screen glow"},
 {t:148.2,d:4,type:"sparkle",col:["white"],dens:.25,rate:8,label:"Shining: white sparkle everywhere"},
 {t:167.3,d:3,type:"rain",n:16,col:"red",speed:30,label:"Fire pup tumbles: red drops fall all over"},
 {t:171,d:.8,type:"pulse",col:"white",a:.5,label:"Whoops! soft white bump"},
 {t:182.9,d:2.8,type:"streaks",n:4,cols:["pink","purple","teal"],dur:1.6,w:7,label:"Rocker racer: four pink/purple/teal streaks race across different parts"},
 {t:189,d:12,type:"beat",cols:["pink","purple","teal"],label:"Her speakers blare: color bursts pulse with the music everywhere"},
 {t:197.2,d:3,type:"sparkle",col:["white","pink"],dens:.3,rate:14,label:"Air guitar: strobe sparkle everywhere"},
 {t:202.9,d:1.6,type:"pulse",col:"yellow",a:1.3,label:"Surge of solar power: whole-blanket flash"},
 {t:205.6,d:3,type:"streaks",n:4,cols:["green","yellow"],dur:1.7,w:7,label:"Solar racer: green/yellow streaks everywhere"},
 {t:208,d:9,type:"sparkle",col:["yellow","white"],dens:.14,label:"Solar panels catch the sun: yellow glints everywhere"},
 {t:218.3,d:1,type:"streaks",n:6,cols:["white","yellow"],dur:.45,w:6,tail:40,label:"Faster than light: six lightning-quick streaks"},
 {t:224.1,d:2.6,type:"wave",cols:["blue","cyan","blue"],w:14,ang:2.2,label:"Wide-wheels racer: an extra-wide blue wave rolls over the whole blanket"},
 {t:240,d:14,type:"shade",a:.45,fin:3,fout:2,label:"Sneaky rival announced: the whole blanket dusks toward purple"},
 {t:253.4,d:3.4,type:"streaks",n:3,cols:["purple","orange","purple"],dur:2.2,w:8,label:"Spotted racer: purple/orange streaks…"},
 {t:257,d:1.4,type:"pulse",col:"orange",a:.8,label:"…screech to a halt: orange flash"},
 {t:257,d:1.2,type:"sparkle",col:["orange","white"],dens:.4,rate:16,label:"…brake sparks everywhere"},
 {t:263.4,d:1.2,type:"streaks",n:2,cols:["purple","orange"],dur:1,w:7,label:"Fast (2 streaks)"},
 {t:263.9,d:1,type:"streaks",n:3,cols:["purple","orange"],dur:.7,w:7,label:"Faster (3)"},
 {t:264.7,d:.8,type:"streaks",n:5,cols:["purple","orange"],dur:.45,w:7,tail:34,label:"Fastest (5)"},
 {t:266,d:7.5,type:"spin",cols:["purple","orange"],label:"Spins in circles: purple/orange colors wheel around the whole blanket"},
 {t:271,d:11,type:"haze",col:"gray",a:.55,label:"Tire smoke drifts over everything"},
 {t:276,d:7,type:"haze",col:"tan",a:.45,label:"Rival kicks up dust: tan haze"},
 {t:299.5,d:19,type:"tint",col:[255,175,40],a:.62,flick:.25,fin:1.5,fout:2,label:"Gold trophy: the whole blanket warms to gold…"},
 {t:301.5,d:16,type:"sparkle",col:["gold","white"],dens:.18,label:"…with gold glints everywhere"},
 {t:312,d:9,type:"haze",col:"gray",a:.28,label:"Talk of the rival town: a little gray mist creeps in"},
 {t:321.8,d:2.2,type:"streaks",n:4,cols:["red","white","red"],dur:1.5,w:11,tail:30,label:"Star racer rockets in: big red/white streaks across every part"},
 {t:327.2,d:2.2,type:"bursts",n:3,cols:["red","white"],label:"It's him!: red/white bursts in three places"},
 {t:332.4,d:4,type:"sparkle",col:["white"],dens:.3,label:"Sparkling smile: white twinkle everywhere"},
 {t:336.4,d:6,type:"bursts",n:4,cols:["red","yellow","blue","pink","teal","green"],label:"Crowd goes wild: confetti bursts all over"},
 {t:336.6,d:5.5,type:"sparkle",col:["red","yellow","blue","pink","teal","green"],dens:.3,rate:10,label:"…and confetti twinkle"},
 {t:344.2,d:1.4,type:"pops",n:5,cols:["red","blue","yellow","pink","teal"],r:12,label:"Five excited whoas: pops scattered over the blanket"},
 {t:353,d:5,type:"sparkle",col:["white","amber"],dens:.08,label:"Pit-crew announcement: building twinkle"},
 {t:365,d:5.4,type:"wave",cols:["red","white","red"],w:12,ang:5.2,label:"Pit-crew truck rolls in: a red/white wave rolls across everything…"},
 {t:369.8,d:10,type:"tint",col:[255,60,40],a:.25,fin:.6,fout:2,label:"…and parks: a warm red glow"},
 {t:370.5,d:2.2,type:"pops",n:3,cols:["red","blue","yellow"],r:12,label:"Pups react: three pops in different places"},
 {t:375,d:3,type:"bursts",n:3,cols:["red","blue","yellow","green","pink"],label:"The pit crew is the pups!: celebration bursts"},
 {t:379.1,d:.8,type:"pops",n:2,cols:["green"],r:12,label:"Amazing! pops"},
 {t:390.8,d:6.4,type:"scan",label:"Wrist tap: high-tech cyan scan sweeps the whole blanket"},
 {t:396.9,d:2.2,type:"pops",n:3,cols:["cyan","yellow"],r:12,label:"Whoa! Amazing! pops"},
 {t:399.8,d:42,type:"shade",a:.5,fin:4,label:"Rival glares: the whole blanket dusks toward purple…"},
 {t:400,d:10,type:"sparkle",col:["amber"],dens:.05,rate:3,label:"…with amber glints here and there"},
 {t:427,d:15,type:"goo",n:12,label:"Secret sticky glue: green goo blobs ooze in all over"},
 {t:434,d:1.2,type:"pulse",col:"purple",a:.8,label:"Cheating plan: purple pulse"},
 {t:437,d:5,type:"shade",a:.75,fin:2,label:"Bad-guy crew mentioned: the purple deepens"}
];

function amp(e,t){const fin=e.fin??.25,fout=e.fout??.6,dt=t-e.t;return cl(dt/fin)*cl((e.t+e.d-t)/fout)}
const col=n=>Array.isArray(n)?n:C[n];
function comet(c,L,x0,y0,x1,y1,k,cols,w,tail){
  const dx=x1-x0,dy=y1-y0,len=Math.hypot(dx,dy),ux=dx/len,uy=dy/len,head=k*len,px=L.x-x0,py=L.y-y0,s=px*ux+py*uy,d=-px*uy+py*ux;
  if(Math.abs(d)>w)return c;const bh=head-s;let I;if(bh<0)I=cl(1+bh/4);else if(bh<4)I=1;else I=cl(1-(bh-4)/(tail-4));if(I<=0)return c;
  I*=1-Math.pow(Math.abs(d)/w,2);return paint(c,col(cols[Math.min(cols.length-1,Math.floor((d+w)/(2*w)*cols.length))]),I*1.15)}
function apply(e,c,L,t){
  const dt=t-e.t,k=dt/e.d,a=amp(e,t),seed=Math.round(e.t*10);
  switch(e.type){
  case "pulse":{const p=Math.exp(-dt*4)*cl(dt/.06),v=.75+.25*nz(L.x*1.4,L.y*1.4,t*2);return paint(c,col(e.col),p*(e.a||1)*v)}
  case "tint":{let m=a*e.a*(.75+.25*nz(L.x,L.y,t*.7));if(e.smudge)m*=.7+.3*nz(L.x*2.5,L.y*2.5,3);if(e.flick)m*=1-e.flick*(.5+.5*Math.sin(t*7+Math.sin(t*2.3)*2+L.i*.3));return mix(c,col(e.col),m)}
  case "sparkle":{const rate=e.rate||6,tt=t*rate+hash(L.i,9),b=Math.floor(tt),f=tt-b;
    if(hash(L.i,b)<e.dens){const cs=e.col,cc=col(cs[Math.floor(hash(L.i,b+7)*cs.length)]);return paint(c,cc,Math.pow(Math.sin(Math.PI*f),2)*a*1.1)}return c}
  case "streaks":{let out=c;const dur=e.dur,tail=e.tail||24;
    for(let j=0;j<e.n;j++){const st=e.t+(e.d-dur)*(e.n>1?j/(e.n-1):0),kk=(t-st)/dur;if(kk<0||kk>1.25)continue;
      const ang=hash(seed,j)*6.283,off=((j+.5)/e.n-.5)*40+(hash(seed,j+20)-.5)*8,ux=Math.cos(ang),uy=Math.sin(ang),cx=25-uy*off,cy=30+ux*off;
      out=comet(out,L,cx-ux*48,cy-uy*48,cx+ux*48,cy+uy*48,kk,e.cols,e.w||7,tail)}return out}
  case "wave":{const ux=Math.cos(e.ang),uy=Math.sin(e.ang),s=(L.x-25)*ux+(L.y-30)*uy,pos=-48+easeOut(k)*96*1.05,d=s-pos;
    const band=Math.exp(-d*d/(2*e.w*e.w/4)),cs=e.cols.map(col),cc=cs[Math.min(cs.length-1,Math.floor(cl((d/e.w+1)/2)*cs.length))];return paint(c,cc,band*1.1)}
  case "beat":{const P=e.cols.map(col),n=(nz(L.x*1.3,L.y*1.3,t*2)+1)/2,idx=Math.floor(n*P.length*1.999)%P.length;return paint(c,P[idx],Math.pow(envAt(t),1.8)*a*1.1*(n>.35?1:.3))}
  case "dots":{let out=c;for(let j=0;j<e.n;j++){const on=e.t+e.stagger*j/e.n;if(t<on)continue;const x=4+hash(seed,j)*42,y=4+hash(seed,j+30)*52,d=dist(L,x,y),
      p=cl((t-on)/.15)*(.8+.2*Math.sin(t*4+j));out=paint(out,col(e.col),Math.pow(cl(1-d/e.r),1.1)*a*1.1*p)}return out}
  case "pops":{let out=c;for(let j=0;j<e.n;j++){const st=e.t+(e.d-.6)*(e.n>1?j/(e.n-1):0),u=t-st;if(u<0||u>.8)continue;const x=5+hash(seed,j)*40,y=5+hash(seed,j+40)*50,d=dist(L,x,y);
      out=paint(out,col(e.cols[j%e.cols.length]),Math.pow(cl(1-d/e.r),1.2)*Math.exp(-u*5)*cl(u/.06)*1.3)}return out}
  case "bursts":{let out=c;const cs=e.cols.map(col);for(let j=0;j<e.n;j++){const x=6+hash(seed,j)*38,y=6+hash(seed,j+50)*48,st=e.t+j*.18,u=(t-st)/(e.d-.4);if(u<0||u>1)continue;
      const R=easeOut(u)*30,d=dist(L,x,y),ring=Math.exp(-Math.pow(d-R,2)/18)*(1-u);out=paint(out,cs[Math.floor(hash(L.i,13+j)*cs.length)],ring*1.2)}return out}
  case "rain":{let out=c;for(let j=0;j<e.n;j++){const x=2+hash(seed,j)*46,y=((hash(seed,j+60)*70+dt*e.speed)%75)-8,d=dist(L,x,y);out=paint(out,col(e.col),Math.pow(cl(1-d/6),1.1)*a*1.1)}return out}
  case "spin":{const th=Math.atan2(L.y-30,L.x-25),ph=th-dt*3.2,f=(Math.sin(ph*2)+1)/2;return paint(c,mix(col(e.cols[0]),col(e.cols[1]),f),a*.85)}
  case "haze":{const m=cl(k*2.2)*(.55+.45*(nz(L.x*1.5,L.y*1.5,t*.8)+1)/2);return mix(c,col(e.col),m*a*e.a)}
  case "shade":{const m=(.7+.3*nz(L.x,L.y,t*.5));return mix(c,C.shadow,m*a*(e.a||.6))}
  case "goo":{let out=c;for(let j=0;j<e.n;j++){const x=3+hash(seed,j)*44,y=3+hash(seed,j+70)*54,R=6*easeOut(k*3-j*.12)+Math.sin(t*2+j)*1,d=dist(L,x,y);out=mix(out,C.goo,cl((R-d)/4)*a*.85)}return out}
  case "scan":{const pos=(dt*32)%78-9,band=Math.exp(-Math.pow(L.y-pos,2)/8);let out=paint(c,C.cyan,band*a*1.1);if(hash(L.i,3)<k)out=mix(out,[150,240,255],.35*a);return out}
  }
  return c;
}
const END=441.7;
/* ---------- staying power: an effect keeps going (motion repeats, glows hold) until it has been enjoyed
   or the next effect of the same kind takes its place, then it fades out slowly instead of snapping back ---------- */
const LAYER={tint:"mood",shade:"mood",haze:"mood",sparkle:"sparkle",beat:"sparkle",dots:"held",goo:"held"};
const MOTION={streaks:1,wave:1,pulse:1,pops:1,bursts:1,rain:1,spin:1,scan:1};
const REPS=3,GAP=.8,MAX_REPEAT=10,MIN_HOLD=8,HANDOFF=.8,SLOW_FADE=2.5;
const PLAN=CUES.map((e,i)=>{const layer=LAYER[e.type]||"motion",motion=!!MOTION[e.type],period=e.d+GAP;
  const natural=motion?Math.max(e.d,Math.min(REPS*period,MAX_REPEAT)):Math.max(e.d,MIN_HOLD);
  const next=CUES.slice(i+1).find(o=>(LAYER[o.type]||"motion")===layer&&o.t>e.t+.05);
  const cut=next?next.t+HANDOFF:Infinity,end=Math.min(e.t+natural+SLOW_FADE,cut,END+1.5),replaced=cut<e.t+natural+SLOW_FADE;
  return{e,motion,period,end,fout:replaced?HANDOFF:SLOW_FADE}});
function at(t){
  let si=0;for(let i=0;i<SCENES.length;i++)if(t>=SCENES[i].t)si=i;
  const s=SCENES[si],prev=si>0?SCENES[si-1]:null,xf=prev?cl((t-s.t)/2):1;
  const act=[];
  for(const q of PLAN){const e=q.e;if(t<e.t||t>=q.end)continue;
    const outer=cl((t-e.t)/.25)*cl((q.end-t)/q.fout);
    if(q.motion){const n=Math.floor((t-e.t)/q.period),ts=e.t+n*q.period;if(t-ts>=e.d)continue;   // the gap between repeats
      act.push({c:Object.assign({},e,{t:ts}),w:outer*Math.pow(.82,n)})}                           // each repeat a little softer
    else act.push({c:Object.assign({},e,{d:q.end-e.t,fout:q.fout}),w:1})}
  const endFade=cl((END+1.5-t)/1.5);
  return (x,y,i)=>{const L={x:x*W,y:y*H,i};let c=bg(s.id,L,t);if(xf<1)c=mix(bg(prev.id,L,t),c,xf);
    for(const a of act){const c2=apply(a.c,c,L,t);c=a.w>=1?c2:mix(c,c2,a.w)}
    return [Math.max(0,c[0]*endFade),Math.max(0,c[1]*endFade),Math.max(0,c[2]*endFade)]}}
const show={id:'race-day-whole',ver:2,title:'Race Day: whole blanket',dur:END,slot:13,at,cues:CUES,scenes:SCENES};
if(typeof window!=='undefined'){window.LullyAudioShows=window.LullyAudioShows||[];window.LullyAudioShows.push(show)}
if(typeof module!=='undefined')module.exports=show;
})();
