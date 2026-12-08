// Lully test show: "Race Day" — light cues written by hand for a 7:22 recording the owner plays from their own device.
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

/* ---------- background scenes ---------- */
const SCENES=[
 {t:0,id:"intro",label:"Opening: warm ember glow for the fire-pup host",sw:"#ff6a1a"},
 {t:13.6,id:"theme",label:"Theme song: team colors pulse with the beat",sw:"#ffcc22"},
 {t:51.4,id:"stadium",label:"Stadium on a sunny afternoon: blue sky, sun glow in one corner. Holds for the rest of the story",sw:"#3d8bff"}
];
function bg(id,L,t){
  const n=nz(L.x,L.y,t);
  if(id==="intro") return sc(mix([255,55,10],[255,150,30],(n+1)/2),.32+.18*(nz(L.y,L.x,t*1.7)+1)/2);
  if(id==="theme"){
    const P=[C.red,C.blue,C.yellow,C.teal,C.pink];
    const f=(nz(L.x*.9,L.y*.9,t*1.6)+1)/2+t*.04;const idx=Math.floor(f*P.length)%P.length;
    const e=envAt(t);return sc(P[idx],.12+.88*e*e);
  }
  /* stadium */
  let c=sc(mix([10,70,225],[70,150,255],(n+1)/2*.8),.62);
  const d=dist(L,38,13);c=mix(c,[255,190,70],Math.pow(cl(1-d/15),1.6)*.85);
  return c;
}
function sceneAt(t){let s=SCENES[0];for(const x of SCENES)if(t>=x.t)s=x;return s}

/* ---------- effects (t = start sec, d = duration sec) ---------- */
const CUES=[
 {t:11.8,d:.7,type:"pop",x:15,y:18,col:"red",r:14,label:"Catchphrase: three quick pops (red)"},
 {t:12.4,d:.7,type:"pop",x:36,y:32,col:"yellow",r:14,label:"…yellow"},
 {t:13,d:.9,type:"pop",x:20,y:46,col:"blue",r:16,label:"…blue"},
 {t:59.5,d:5,type:"sparkle",col:["white","yellow"],dens:.35,x:38,y:13,r:16,label:"Sun is shining: glints around the sun"},
 {t:72.8,d:5.5,type:"sparkle",col:["white","amber"],dens:.12,label:"Crowd cheering: camera-flash twinkles everywhere"},
 {t:79.6,d:21,type:"lights",label:"Starting lights fly in and settle mid-blanket, glowing red"},
 {t:88.6,d:1.4,type:"pop",x:12,y:46,col:"amber",r:12,label:"Barrier wall set down: soft amber thud"},
 {t:101,d:17,type:"sparkle",col:["white"],dens:.03,fout:3,label:"Fans waiting for the star racer: faint anticipation twinkle"},
 {t:124.8,d:36,type:"screen",wipe:138.2,shine:148.2,label:"Big video screen glows; smudged until it's wiped clean, then shines"},
 {t:167.3,d:3,type:"tumble",col:"red",label:"Fire pup tumbles down the ladder: red drops fall"},
 {t:171,d:.8,type:"pop",x:30,y:50,col:"white",r:12,label:"Whoops! landing pop"},
 {t:182.9,d:2.2,type:"comet",cols:["pink","purple","teal"],w:9,label:"Rocker racer zooms in: pink/purple/teal streak across the middle"},
 {t:189,d:12,type:"beat",cols:["pink","purple","teal"],label:"Her speakers blare: color bursts pulse with the music"},
 {t:197.2,d:3,type:"sparkle",col:["white","pink"],dens:.3,rate:14,label:"Air guitar: quick strobe sparkle"},
 {t:202.9,d:1.6,type:"pop",x:25,y:30,col:"yellow",r:60,label:"Surge of solar power: whole-blanket flash"},
 {t:205.6,d:2.4,type:"comet",cols:["green","yellow"],w:8,from:[60,-8],to:[-10,62],label:"Solar racer bolts in: green/yellow streak"},
 {t:208,d:9,type:"sparkle",col:["yellow","white"],dens:.14,label:"Solar panels catch the sun: yellow glints"},
 {t:218.3,d:.6,type:"comet",cols:["white","yellow"],w:7,tail:40,from:[-10,30],to:[60,30],label:"Faster than light: lightning-quick white streak"},
 {t:224.1,d:2.6,type:"comet",cols:["blue","cyan","blue"],w:15,label:"Wide-wheels racer: extra-wide blue streak"},
 {t:240,d:14,type:"shade",x:5,y:55,r:30,fout:2,label:"Sneaky rival is announced: a purple shadow slides in"},
 {t:253.4,d:6,type:"comet",cols:["purple","orange","purple"],w:9,stop:.55,from:[60,58],to:[-10,0],label:"Spotted racer arrives and screeches to a halt mid-blanket"},
 {t:257,d:1,type:"sparkle",col:["orange","white"],dens:.6,rate:16,x:30,y:33,r:9,label:"…orange brake sparks"},
 {t:263.4,d:1.1,type:"comet",cols:["purple","orange"],w:7,label:"Fast"},
 {t:263.9,d:.75,type:"comet",cols:["purple","orange"],w:7,from:[60,10],to:[-10,50],label:"Faster"},
 {t:264.7,d:.45,type:"comet",cols:["purple","orange"],w:7,tail:34,from:[0,62],to:[50,-2],label:"Fastest"},
 {t:266,d:7.5,type:"swirl",x:25,y:31,r:10,label:"Spins her car in circles: purple/orange swirl in one spot"},
 {t:271,d:11,type:"haze",col:"gray",x:25,y:31,a:.6,label:"Tire smoke spreads"},
 {t:276,d:7,type:"haze",col:"tan",x:28,y:34,a:.5,label:"Rival kicks up dust: tan haze"},
 {t:299.5,d:19,type:"glow",x:12,y:47,r:11,col:"gold",flick:.15,label:"Gold trophy: warm gold glow in one spot"},
 {t:301.5,d:16,type:"sparkle",col:["gold","white"],dens:.45,x:12,y:47,r:11,label:"…with glints"},
 {t:312,d:9,type:"haze",col:"gray",x:48,y:5,a:.32,label:"Talk of the rival town: a little gray mist creeps in"},
 {t:321.8,d:1.9,type:"comet",cols:["red","white","red"],w:13,tail:30,label:"Star racer rockets in: big red/white streak through the middle"},
 {t:327.2,d:2.2,type:"burst",cols:["red","white"],x:25,y:30,label:"It's him!: red/white burst"},
 {t:332.4,d:4,type:"sparkle",col:["white"],dens:.3,label:"Sparkling smile: white twinkle"},
 {t:336.4,d:6,type:"burst",cols:["red","yellow","blue","pink","teal","green"],x:25,y:30,label:"Crowd goes wild: confetti burst"},
 {t:344.2,d:.5,type:"pop",x:10,y:12,col:"red",r:11,label:"Five excited whoas: pops around the blanket"},
 {t:344.45,d:.5,type:"pop",x:40,y:18,col:"blue",r:11,label:"…"},
 {t:344.7,d:.5,type:"pop",x:22,y:34,col:"yellow",r:11,label:"…"},
 {t:345,d:.5,type:"pop",x:42,y:48,col:"pink",r:11,label:"…"},
 {t:345.25,d:.6,type:"pop",x:10,y:54,col:"teal",r:11,label:"…"},
 {t:353,d:5,type:"sparkle",col:["white","amber"],dens:.08,label:"Pit-crew announcement: building twinkle"},
 {t:365,d:15,type:"glow",x0:62,y0:60,arrive:5.1,x:25,y:32,r:12,col:"red",label:"Pit-crew truck rolls in and stops in the middle"},
 {t:370.5,d:.6,type:"pop",x:9,y:14,col:"red",r:11,label:"Pups react: three pops"},
 {t:371.3,d:.6,type:"pop",x:42,y:12,col:"blue",r:11,label:"…"},
 {t:372,d:.7,type:"pop",x:40,y:52,col:"yellow",r:11,label:"…"},
 {t:375,d:3,type:"burst",cols:["red","blue","yellow","green","pink"],x:25,y:32,label:"The pit crew is the pups!: celebration burst"},
 {t:379.1,d:.8,type:"pop",x:12,y:44,col:"green",r:12,label:"Amazing! pop"},
 {t:390.8,d:6.4,type:"scan",label:"Wrist tap: truck transforms into a high-tech repair station (cyan scan)"},
 {t:396.9,d:.6,type:"pop",x:38,y:20,col:"cyan",r:12,label:"Whoa! pop"},
 {t:398.4,d:.7,type:"pop",x:14,y:42,col:"yellow",r:12,label:"Amazing! pop"},
 {t:399.8,d:42,type:"shade",x:6,y:8,r:24,grow:20,label:"Rival glares: purple shadow takes a corner…"},
 {t:400,d:10,type:"eyes",x:9,y:12,label:"…two amber glints glare out of it"},
 {t:427,d:15,type:"goo",label:"Secret sticky glue: green goo blobs ooze in"},
 {t:434,d:1.2,type:"pop",x:30,y:28,col:"purple",r:20,label:"Cheating plan: purple pulse"},
 {t:437,d:5,type:"shade",x:44,y:56,r:20,grow:22,a:.7,label:"Bad-guy crew mentioned: shadow spreads from the far corner"}
];

function amp(e,t){const fin=e.fin??.25,fout=e.fout??.6,dt=t-e.t;return cl(dt/fin)*cl((e.t+e.d-t)/fout)}
const col=n=>C[n];

function apply(e,c,L,t){
  const dt=t-e.t,k=dt/e.d,a=amp(e,t);
  switch(e.type){
  case "pop":{const d=dist(L,e.x,e.y),p=Math.exp(-dt*5)*cl(dt/.06);return paint(c,col(e.col),Math.pow(cl(1-d/e.r),1.2)*p*1.3)}
  case "glow":{let x=e.x,y=e.y;if(e.arrive){const q=easeOut(dt/e.arrive);x=e.x0+(e.x-e.x0)*q;y=e.y0+(e.y-e.y0)*q}
    const f=1-(e.flick||0)*(.5+.5*Math.sin(t*9+Math.sin(t*3.1)*2));const d=dist(L,x,y);
    return paint(c,col(e.col),Math.pow(cl(1-d/e.r),1.1)*a*f*1.15)}
  case "sparkle":{if(e.r&&dist(L,e.x,e.y)>e.r)return c;const rate=e.rate||6,tt=t*rate+hash(L.i,9),b=Math.floor(tt),f=tt-b;
    if(hash(L.i,b)<e.dens){const cs=e.col,cc=col(cs[Math.floor(hash(L.i,b+7)*cs.length)]);return paint(c,cc,Math.pow(Math.sin(Math.PI*f),2)*a*1.1)}return c}
  case "comet":{const [x0,y0]=e.from||[-12,6],[x1,y1]=e.to||[62,54];const dx=x1-x0,dy=y1-y0,len=Math.hypot(dx,dy),ux=dx/len,uy=dy/len;
    let tail=e.tail||24,kk=k,hold=1;if(e.stop){kk=easeOut(k/.45)*e.stop;if(k>.45){tail*=cl(1-(k-.45)/.25);hold=cl(1-(k-.75)/.25)}}
    const head=kk*len,px=L.x-x0,py=L.y-y0,s=px*ux+py*uy,d=-px*uy+py*ux,w=e.w||8;if(Math.abs(d)>w)return c;
    const bh=head-s;let I;if(bh<0)I=cl(1+bh/4);else if(bh<4)I=1;else I=tail>4?cl(1-(bh-4)/(tail-4)):0;
    if(e.stop&&k>.45&&bh>=-4&&bh<6)I=Math.max(I,hold);if(I<=0)return c;I*=1-Math.pow(Math.abs(d)/w,2);
    const cs=e.cols,cc=col(cs[Math.min(cs.length-1,Math.floor((d+w)/(2*w)*cs.length))]);
    return paint(c,cc,I*1.15)}
  case "beat":{const P=e.cols.map(col),n=(nz(L.x*1.3,L.y*1.3,t*2)+1)/2,idx=Math.floor(n*P.length*1.999)%P.length;
    const ev=envAt(t);return paint(c,P[idx],Math.pow(ev,1.8)*a*1.1*(n>.35?1:.3))}
  case "lights":{let out=c;for(let j=0;j<3;j++){const q=easeOut(k/.3),tx=24+j*6,ty=22,sx=55+j*4,sy=-6;
    const x=sx+(tx-sx)*q,y=sy+(ty-sy)*q+Math.sin(q*Math.PI)*-6,d=dist(L,x,y);const pul=k>.3?.8+.2*Math.sin(t*4+j):1;
    out=paint(out,C.red,Math.pow(cl(1-d/6.5),1.1)*a*1.1*pul)}return out}
  case "screen":{const cx=25,cy=29,hw=14,hh=9.5,ex=cl(1-Math.max(0,Math.abs(L.x-cx)-hw)/3),ey=cl(1-Math.max(0,Math.abs(L.y-cy)-hh)/3),m=ex*ey;if(!m)return c;
    const line=cx-hw-3+(t-e.wipe)/3*(2*hw+6);const clean=t<e.wipe?0:(L.x<line?1:0);
    const smudge=.32+.12*nz(L.x*2,L.y*2,1.7);let b=clean?1:smudge;let out=mix(c,sc([215,230,255],b),m*.9*a);
    if(Math.abs(L.x-line)<2.5&&t>e.wipe&&t<e.wipe+3)out=paint(out,C.white,m*.8);
    if(t>e.shine&&t<e.shine+4){const tt=t*8+hash(L.i,4),bb=Math.floor(tt);if(hash(L.i,bb)<.3)out=paint(out,C.white,m*Math.sin(Math.PI*(tt-bb)))}return out}
  case "tumble":{let out=c;for(let j=0;j<5;j++){const x=8+hash(j,5)*34,y=-6+dt*28+hash(j,6)*14+j*3,d=dist(L,x,y);out=paint(out,col(e.col),Math.pow(cl(1-d/7),1.1)*a*1.1)}return out}
  case "swirl":{const dx=L.x-e.x,dy=L.y-e.y,rr=Math.hypot(dx,dy),th=Math.atan2(dy,dx),ring=Math.exp(-Math.pow(rr-e.r,2)/18);let out=c;
    [[0,C.purple],[Math.PI,C.orange]].forEach(([o,cc])=>{let df=th-(dt*5.5+o);df=Math.atan2(Math.sin(df),Math.cos(df));out=paint(out,cc,Math.exp(-df*df/.5)*ring*a*1.1)});return out}
  case "haze":{const R=6+easeOut(k*1.4)*55,d=dist(L,e.x,e.y),m=cl((R-d)/14)*(.65+.35*nz(L.x*1.5,L.y*1.5,t*.8));return mix(c,col(e.col),m*a*e.a)}
  case "shade":{const R=e.r+(e.grow||0)*cl(k),d=dist(L,e.x,e.y),m=cl((R-d)/12)*(.8+.2*nz(L.x,L.y,t));return mix(c,C.shadow,m*a*(e.a||.78))}
  case "eyes":{let out=c;[[-3,0],[3,0]].forEach(([ox])=>{const d=dist(L,e.x+ox,e.y),bl=(Math.sin(dt*1.3)>.96)?0:1;out=paint(out,C.amber,Math.pow(cl(1-d/4.5),1.1)*a*bl*1.1)});return out}
  case "goo":{let out=c;for(let j=0;j<7;j++){const x=5+hash(j,11)*40,y=5+hash(j,12)*50,R=8*easeOut(k*3-j*.25)+Math.sin(t*2+j)*1.2,d=dist(L,x,y);
    out=mix(out,C.goo,cl((R-d)/4)*a*.85)}return out}
  case "scan":{const pos=(dt*32)%78-9,band=Math.exp(-Math.pow(L.y-pos,2)/8);let out=paint(c,C.cyan,band*a*1.1);
    if(hash(L.i,3)<k)out=mix(out,[150,240,255],.35*a);return out}
  case "burst":{const R=easeOut(k)*50,d=dist(L,e.x,e.y),ring=Math.exp(-Math.pow(d-R,2)/22)*(1-k);const cs=e.cols.map(col);
    let out=paint(c,cs[Math.floor(hash(L.i,13)*cs.length)],ring*1.2);const tt=t*10+hash(L.i,14),b=Math.floor(tt);
    if(d<R&&hash(L.i,b)<.35*(1-k))out=paint(out,cs[Math.floor(hash(L.i,b+3)*cs.length)],Math.sin(Math.PI*(tt-b))*1.1);return out}
  }
  return c;
}


const END=441.7;
function at(t){
  let si=0;for(let i=0;i<SCENES.length;i++)if(t>=SCENES[i].t)si=i;
  const s=SCENES[si],prev=si>0?SCENES[si-1]:null,xf=prev?cl((t-s.t)/2):1;
  const act=CUES.filter(e=>t>=e.t&&t<e.t+e.d),endFade=cl((END+1.5-t)/1.5);
  return (x,y,i)=>{const L={x:x*W,y:y*H,i};let c=bg(s.id,L,t);if(xf<1)c=mix(bg(prev.id,L,t),c,xf);
    for(const e of act)c=apply(e,c,L,t);return [Math.max(0,c[0]*endFade),Math.max(0,c[1]*endFade),Math.max(0,c[2]*endFade)]}}
const show={id:'race-day',ver:1,title:'Race Day: original (one spot at a time)',dur:END,slot:14,at,cues:CUES,scenes:SCENES};
if(typeof window!=='undefined'){window.LullyAudioShows=window.LullyAudioShows||[];window.LullyAudioShows.push(show)}
if(typeof module!=='undefined')module.exports=show;
})();
