// Trang web thử 12 servo. Gửi lệnh qua WebSocket cổng 81 (xem xuLy() trong robot_nhen.ino).
#pragma once
const char TRANG[] PROGMEM = R"HTML(<!doctype html><html lang=vi><meta charset=utf-8>
<meta name=viewport content="width=device-width,initial-scale=1"><title>Robot nhện</title>
<style>
:root{--n:#f6f8fa;--b:#d0d7de;--x:#0969da;--c:#1f2328;--m:#57606a;--d:#cf222e;--l:#1a7f37}
*{box-sizing:border-box}body{margin:0;font-family:system-ui,sans-serif;background:var(--n);color:var(--c)}
header{position:sticky;top:0;z-index:5;background:#fff;border-bottom:1px solid var(--b);padding:8px 14px;display:flex;flex-wrap:wrap;gap:8px;align-items:center}
h1{font-size:17px;margin:0 8px 0 0}.den{width:10px;height:10px;border-radius:50%;background:#bbb;display:inline-block}.ok{background:var(--l)}.loi{background:var(--d)}
.tt{font-size:13px;color:var(--m);display:flex;gap:6px;align-items:center}.pin{font-weight:600}
.cum{display:flex;gap:6px;flex-wrap:wrap;margin-left:auto}
button{padding:8px 12px;border:1px solid var(--b);border-radius:8px;background:var(--n);font-size:14px;cursor:pointer;color:var(--c)}
button:active{background:#ddf4ff}.chinh{background:var(--x);border-color:var(--x);color:#fff}.nguy{background:var(--d);border-color:var(--d);color:#fff;font-weight:600}
.bat{background:var(--l);border-color:var(--l);color:#fff}
main{max-width:1200px;margin:auto;padding:12px;display:grid;gap:12px;grid-template-columns:minmax(0,1fr) 290px minmax(0,1fr);grid-template-areas:"c1 than c2" "c4 than c3" "ch than ch"}
@media(max-width:860px){main{grid-template-columns:minmax(0,1fr);grid-template-areas:"than" "ch" "c1" "c2" "c3" "c4";padding:8px}.than{position:static}}
@media(max-width:480px){.nho{width:32px;font-size:13px}.ten{width:34px}.so{width:40px;font-size:15px}.cum button{padding:7px 9px}.n5{display:none}}
.than{grid-area:than;background:#fff;border:1px solid var(--b);border-radius:12px;padding:12px;display:flex;flex-direction:column;gap:8px;align-self:start;position:sticky;top:64px}
.than svg{width:100%;max-width:200px;margin:auto;display:block}
.chan{align-self:start;background:#fff;border:1px solid var(--b);border-radius:12px;padding:10px 12px}
.chan h2{font-size:15px;margin:0 0 6px;display:flex;justify-content:space-between;align-items:center}
.chan h2 small{font-weight:400;color:var(--m);font-size:12px}
.khop{border-radius:8px;padding:6px 8px;margin:0 -8px;cursor:pointer}.khop.chon{background:#ddf4ff;outline:2px solid var(--x)}
.dong{display:flex;align-items:center;gap:6px}.ten{width:46px;font-size:13px;color:var(--m)}
.so{width:48px;text-align:right;font-weight:700;font-variant-numeric:tabular-nums;font-size:17px}
input[type=range]{flex:1;min-width:40px;width:100%;height:30px;accent-color:var(--x)}
.nho{padding:6px 0;width:38px;font-size:14px}
.tha .so{color:#8c959f}.tha input{accent-color:#8c959f}
.o2{border:1px solid var(--b);border-radius:10px;padding:10px;background:var(--n)}
.hc{display:flex;align-items:center;gap:6px;margin:5px 0;font-size:13px}.hc>span{flex:1;color:var(--m)}.hc b{min-width:42px;text-align:center;font-variant-numeric:tabular-nums}
.hc button{padding:4px 10px;background:#fff}.hc .dat{font-size:12px;padding:4px 8px}.hc button:disabled{opacity:.45}#cluu{font-size:12px;color:var(--m)}.hc .chinh{background:var(--x);color:#fff;padding:6px 16px;font-weight:600}.hc input[type=number]{width:56px;padding:4px;font-size:14px;text-align:center;border:1px solid var(--b);border-radius:6px}.hc .dv{font-style:normal;color:var(--m);width:62px}
.meo{font-size:12px;color:var(--m);line-height:1.5}kbd{border:1px solid var(--b);border-bottom-width:2px;border-radius:4px;padding:0 4px;background:#fff;font-size:11px}
.tabs{display:flex;gap:4px;width:100%;order:9}.tab{border:0;border-bottom:3px solid transparent;border-radius:0;background:none;padding:6px 10px;font-weight:600;color:var(--m)}
.tab.on{color:var(--x);border-color:var(--x)}body:not(.tsv) #m,body:not(.tsv) .cum{display:none}body.tsv #kt{display:none}
#kt{max-width:1200px;margin:auto;padding:12px;display:grid;gap:12px;grid-template-columns:repeat(auto-fit,minmax(280px,1fr))}
.o{background:#fff;border:1px solid var(--b);border-radius:12px;padding:12px}.o h3{margin:0 0 8px;font-size:15px}
.ds{list-style:none;margin:0;padding:0}.ds li{display:flex;gap:8px;padding:5px 0;border-bottom:1px solid #eaeef2;font-size:14px;align-items:baseline}.ds li:last-child{border:0}
.ds .i{width:18px;text-align:center;font-weight:700}.ds .c1{flex:1}.ds .c2{color:var(--m);font-size:12px;text-align:right}
.xanh{color:var(--l)}.vang{color:#9a6700}.dod{color:var(--d)}
.bar{height:12px;background:#eaeef2;border-radius:6px;overflow:hidden;margin:4px 0 10px;position:relative}.bar i{display:block;height:100%;background:var(--x);border-radius:6px;transition:width .3s}
.bar.g i{background:var(--l)}.bar.v i{background:#d4a72c}.bar.r i{background:var(--d)}
.bar.hai i{position:absolute;left:50%;border-radius:0}.bar.hai:after{content:"";position:absolute;left:50%;top:0;bottom:0;width:1px;background:#8c959f}
.nhan{display:flex;justify-content:space-between;font-size:13px}.nhan b{font-variant-numeric:tabular-nums}
.bg{display:grid;grid-template-columns:repeat(auto-fit,minmax(200px,1fr));gap:8px 18px;background:#0d1117;color:#c9d1d9;border-radius:8px;padding:10px 12px;margin-bottom:6px;font-size:12px}
.bc>b{display:block;color:#8b949e;font-weight:600;margin-bottom:2px}.br{display:flex;align-items:center;gap:6px;height:20px}.br span{width:30px;color:#8b949e}
.br i{flex:1;height:8px;background:#21262d;border-radius:4px;overflow:hidden}.br u{display:block;height:100%;background:#388bfd;transition:width .08s}
.br em{width:36px;text-align:right;font-style:normal;font-variant-numeric:tabular-nums;color:#e6edf3}.br small{width:52px;color:#3fb950;font-variant-numeric:tabular-nums}
.br.moi u{background:#3fb950}.br.lech small{color:#d29922}
#nk{max-width:1200px;margin:0 auto;padding:0 12px 12px}body.tsv .log pre{height:200px}.log pre{background:#0d1117;color:#c9d1d9;border-radius:8px;padding:10px;height:320px;overflow:auto;margin:0;font-size:12.5px;line-height:1.45;white-space:pre-wrap}
.log .lo{color:#3fb950}.log .lc{color:#d29922}.log .ll{color:#f85149}.log .lb{color:#58a6ff;font-weight:600}
.hang{display:flex;gap:6px;flex-wrap:wrap;margin-top:8px}
label.sw{display:flex;gap:6px;align-items:center;font-size:14px;cursor:pointer}
@media(min-width:1100px){
body{height:100vh;display:grid;grid-template-columns:minmax(0,1fr) minmax(380px,32vw);grid-template-rows:auto minmax(0,1fr);overflow:hidden}
header{grid-column:1/-1;position:static}
#kt,main{grid-column:1;grid-row:2;max-width:none;margin:0;overflow:auto;min-height:0;align-content:start}
main{grid-template-columns:minmax(0,1fr) minmax(0,1fr) 250px;grid-template-rows:min-content min-content 1fr;grid-template-areas:"c1 c2 than" "c4 c3 than" "ch ch than";gap:10px;padding:10px}#chinh{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:2px 18px;align-content:start}#chinh>.nhan,#chinh>p{grid-column:1/-1}.chan{padding:8px 12px}.khop{padding:3px 8px}.chan h2{margin-bottom:2px}.n5{display:none}
.than{position:static;max-height:100%;overflow:auto;padding:10px;gap:6px}.than>*{flex-shrink:0}.than svg{height:120px;max-height:none}#ngang{height:115px}
#nk{grid-column:2;grid-row:2;max-width:none;margin:0;padding:12px 12px 12px 0;min-height:0;display:flex}
#khunglog{flex:1;display:flex;flex-direction:column;min-height:0}
.log pre,body.tsv .log pre{flex:1;height:auto;min-height:0}
.bg{grid-template-columns:1fr 1fr}
}
</style>
<header><h1>Robot nhện</h1>
<span class=tt><span class=den id=den></span><span id=tt>Đang kết nối…</span> · Pin <span class=pin id=pin>–</span></span>
<nav class=tabs><button class="tab on" id=t1 onclick="tab(0)">Kiểm tra mạch</button><button class=tab id=t2 onclick="tab(1)">Servo (12 khớp)</button></nav><div class=cum><button id=nutOE class=bat onclick="gui('o '+(s.oe?0:1))">Bật servo</button>
<button class=chinh onclick="gui('s')">Tư thế đứng</button><button onclick="gui('c')">Tất cả 90°</button>
<button class=nguy onclick="thaHet()">Thả lỏng hết (Esc)</button></div></header>
<div id=kt>
<section class=o><h3>Kiểm tra mạch</h3><ul class=ds id=ds></ul>
<div class=hang><button onclick="gui('r')">Quét lại I2C</button><button onclick="if(confirm('Khởi động lại ESP32?'))gui('R')">Khởi động lại</button></div></section>
<section class=o><h3>Nguồn &amp; Wi-Fi</h3>
<div class=nhan><span>Pin (sau cầu chia × 4.03)</span><b id=vp>–</b></div><div class=bar id=bp><i></i></div>
<div class=nhan><span>Điện áp tại IO36 (SVP), an toàn ≤ 2.2 V</span><b id=vm>–</b></div><div class=bar id=bm><i></i></div>
<div class=nhan><span>Sóng Wi-Fi</span><b id=vr>–</b></div><div class=bar id=br><i></i></div>
<div class=nhan><span>RAM trống</span><b id=vh>–</b></div><div class=bar id=bh><i></i></div>
<div class=nhan><span>Chạy được</span><b id=vu>–</b></div></section>
<section class=o><h3>MPU6050 (cảm biến nghiêng)</h3><div id=mp>Chưa thấy MPU6050.</div></section>
<section class=o><h3>Thử chân OE (IO17)</h3><p class=meo>Đo bằng đồng hồ giữa IO17 và GND: bấm "Tắt xung" phải ra ≈ 3.3 V, "Bật xung" ra ≈ 0 V. Chưa cắm servo thì an toàn.</p>
<div class=hang><button onclick="gui('e 0')">Tắt xung (HIGH)</button><button onclick="gui('e 1')">Bật xung (LOW)</button></div><p class=meo id=oe></p></section>

</div>
<main id=m></main>
<div id=nk><section class="o log" id=khunglog><h3 style="display:flex;justify-content:space-between">Nhật ký <span><label class=sw style="display:inline-flex;font-weight:400;font-size:13px"><input type=checkbox id=tu checked>tự cuộn</label>
<button class=nho style=width:auto;padding:3px 8px onclick="$('#lg').innerHTML=''">Xóa</button> <button class=nho style=width:auto;padding:3px 8px onclick="taiLog()">Tải về</button></span></h3><div class=nhan style="margin:-2px 0 4px;color:var(--m)"><span>Góc bo đã nhận · ✔ số lệnh bo nhận đủ (vàng = còn thiếu)</span></div><div class=bg id=bg></div><pre id=lg></pre></section></div>
<script>
const TENK=["Hông","Đùi","Gối"],VT=["Trước trái","Trước phải","Sau phải","Sau trái"],O=["c1","c2","c3","c4"];
let s={k:[]},so=null,chon=+(localStorage.chon||0),cho={},keo={};const $=q=>document.querySelector(q);
// ---- WebSocket: gửi góc gộp theo khung hình, không chờ trả lời ----
function mo(){so=new WebSocket('ws://'+location.hostname+':81/');
 so.onopen=()=>{$('#den').className='den ok'};so.onclose=()=>{$('#den').className='den loi';$('#tt').textContent='Mất kết nối, đang nối lại…';setTimeout(mo,800)};
 so.onmessage=e=>{if(e.data[0]=='L')return themLog(e.data.slice(1));if(e.data[0]=='a'){const[_,k,g,u]=e.data.split(' ');nhanK[k]=(nhanK[k]||0)+1;gocNhan[k]=+g;usK[k]=+u;return bang(+k)}const d=JSON.parse(e.data),moi=!s.k.length;
  d.k.forEach((v,i)=>{if(keo[i]&&performance.now()-keo[i]<1500)v[0]=s.k[i][0]});s=d;moi?ve():capNhatHet();kiemTra();for(let i=0;i<12;i++)bang(i)}}
function gui(t){if(so&&so.readyState==1)so.send(t)}
function datGoc(k,g){const c=s.k[k];g=Math.max(c[3],Math.min(c[4],Math.round(g)));if(g===c[0]&&!c[6])return;c[0]=g;c[6]=0;keo[k]=performance.now();if(so&&so.readyState==1){so.send('g '+k+' '+g);daGui++;guiK[k]=(guiK[k]||0)+1}capNhat(k);bang(k)}
let daGui=0,guiK={},nhanK={},usK={},gocNhan={};

// ---- vẽ ----
function ve(){let h=`<section class=than>
 <div class=nhan><b>Nhìn từ trên (hông)</b></div>
 <svg viewBox="-6 -8 212 186"><rect x=65 y=45 width=70 height=80 rx=14 fill=#eaeef2 stroke=#8c959f />
 <text x=100 y=38 text-anchor=middle font-size=11 fill=#57606a>▲ đầu</text>
 ${[[65,45,-1,-1],[135,45,1,-1],[135,125,1,1],[65,125,-1,1]].map((p,i)=>`<line x1=${p[0]} y1=${p[1]} stroke=#0969da stroke-width=6 stroke-linecap=round id=sv${i} />
  <g onclick="chonK(${i*3}+chon%3)" style=cursor:pointer><circle id=sc${i} r=12 fill=#fff stroke=#0969da stroke-width=2 /><text id=st${i} text-anchor=middle font-size=11 font-weight=700 dy=4>${i+1}</text></g>`).join('')}</svg>
 <div class=nhan><b id=tnn>Chân 1 nhìn ngang (đùi, gối)</b></div>
 <svg viewBox="0 0 200 180" id=ngang><circle cx=100 cy=90 r=86 fill=none stroke=#eaeef2 stroke-dasharray="3 4" />
  <line x1=10 y1=90 x2=190 y2=90 stroke=#eaeef2 /><rect x=46 y=76 width=50 height=28 rx=6 fill=#eaeef2 stroke=#8c959f /><text x=71 y=94 text-anchor=middle font-size=10 fill=#57606a>thân</text>
  <line id=nd x1=100 y1=90 stroke=#0969da stroke-width=7 stroke-linecap=round /><line id=ng stroke=#8250df stroke-width=6 stroke-linecap=round />
  <circle cx=100 cy=90 r=5 fill=#0969da /><circle id=nkh r=5 fill=#8250df /><circle id=nmu r=4 fill=#fff stroke=#8250df stroke-width=2 /></svg>
 <div class=nhan style="justify-content:center;gap:16px"><span style=color:#0969da>■ đùi <b id=tnd></b></span><span style=color:#8250df>■ gối <b id=tng></b></span></div>
 <button onclick="if(confirm('Lưu góc hiện tại của 12 khớp làm tư thế đứng?'))gui('S')">Lưu tư thế đứng (12 khớp)</button>
 <p class=meo><kbd>←</kbd><kbd>→</kbd> 1° · <kbd>Shift</kbd> 5° · <kbd>↑</kbd><kbd>↓</kbd> khớp · <kbd>1</kbd>–<kbd>4</kbd> chân · <kbd>Space</kbd> đứng · <kbd>Esc</kbd> thả</p></section>`;
 for(let c=0;c<4;c++){h+=`<section class=chan style="grid-area:${O[c]}"><h2>Chân ${c+1} · ${VT[c]}<small>kênh ${c}, ${4+2*c}, ${5+2*c} <button class=nho style=width:auto;padding:2px 8px onclick="event.stopPropagation();gui('x '+${c*3});gui('x '+${c*3+1});gui('x '+${c*3+2})">thả</button></small></h2>`;
  for(let j=0;j<3;j++){const k=c*3+j;h+=`<div class=khop id=kh${k} onclick="chonK(${k})"><div class=dong><span class=ten title="kênh ${j?3+2*c+j:c}">${TENK[j]}</span><span class=so id=so${k}></span>
   <button class="nho n5" onclick="datGoc(${k},s.k[${k}][0]-5)">−5</button><button class=nho onclick="datGoc(${k},s.k[${k}][0]-1)">−1</button>
   <input type=range id=tr${k} oninput="datGoc(${k},+this.value)"><button class=nho onclick="datGoc(${k},s.k[${k}][0]+1)">+1</button><button class="nho n5" onclick="datGoc(${k},s.k[${k}][0]+5)">+5</button></div></div>`}
  h+='</section>'}
 h+='<section class="chan o2" id=chinh style="grid-area:ch"></section>';
 $('#m').innerHTML=h;capNhatHet();chonK(chon)}
function cd(t,v){return `<span>${t}</span>`}
function veChinh(){const k=chon,v=s.k[k],e=$('#chinh');if(!v||!e)return;const c=Math.floor(k/3);
 if(e.dataset.k!=k){e.dataset.k=k;sua=false;e.innerHTML=`<div class=nhan style="margin-bottom:6px"><b>Chỉnh: chân ${c+1} · ${TENK[k%3]}</b><span>kênh ${k%3?3+2*Math.floor(k/3)+k%3:Math.floor(k/3)}</span></div>
 <div class=hc><span>Bù lệch (trim)</span><button onclick="buoc('tm',-1)">−</button><input type=number id=ctm min=-45 max=45 oninput="doi()" onkeydown="phim(event)"><button onclick="buoc('tm',1)">+</button><i class=dv>°</i></div>
 <div class=hc><label class=sw><input type=checkbox id=cdc onchange="gui('d '+chon+' '+(this.checked?1:0))"> Đảo chiều quay</label><button class=dat onclick="gui('l '+chon+' 0 180')">Bỏ giới hạn</button></div>
 <div class=hc><span>Nhỏ nhất</span><button onclick="buoc('mn',-1)">−</button><input type=number id=cmn min=0 max=180 oninput="doi()" onkeydown="phim(event)"><button onclick="buoc('mn',1)">+</button><button class=dat onclick="$('#cmn').value=s.k[chon][0];doi()" title="Điền góc mà khớp đang đứng lúc này">= góc đang đứng <b class=gh></b></button></div>
 <div class=hc><span>Lớn nhất</span><button onclick="buoc('mx',-1)">−</button><input type=number id=cmx min=0 max=180 oninput="doi()" onkeydown="phim(event)"><button onclick="buoc('mx',1)">+</button><button class=dat onclick="$('#cmx').value=s.k[chon][0];doi()" title="Điền góc mà khớp đang đứng lúc này">= góc đang đứng <b class=gh></b></button></div>
 <div class=hc style="grid-column:1/-1"><button class=chinh id=nluu onclick="luuO()" disabled>Lưu vào bo</button><button id=nhuy onclick="huy()" disabled>Hủy</button><span id=cluu>Sửa số (gõ, −/+, "lấy góc") rồi bấm Lưu hoặc Enter.</span></div>

`}
 document.querySelectorAll('#chinh .gh').forEach(e=>e.textContent=v[0]+'°');const dat=(id,x)=>{if(!sua)$(id).value=x};
 dat('#ctm',v[1]);dat('#cmn',v[3]);dat('#cmx',v[4]);$('#cdc').checked=!!v[2]}
function buoc(o,d){const i=$('#c'+o);i.value=(+i.value||0)+d;doi()}
let sua=false;function doi(){sua=true;$('#nluu').disabled=$('#nhuy').disabled=false;$('#cluu').innerHTML='<b style=color:#9a6700>● Chưa lưu</b>'}
function huy(){sua=false;$('#nluu').disabled=$('#nhuy').disabled=true;$('#cluu').textContent='Đã hủy.';veChinh()}
function phim(e){e.stopPropagation();if(e.key=='Enter')luuO();else if(e.key=='Escape')huy()}
function luuO(){const k=chon,v=s.k[k],tm=Math.max(-45,Math.min(45,Math.round(+$('#ctm').value||0)));
 let mn=Math.max(0,Math.min(180,Math.round(+$('#cmn').value))),mx=Math.max(0,Math.min(180,Math.round(+$('#cmx').value)));
 if(isNaN(mn))mn=v[3];if(isNaN(mx))mx=v[4];if(mn>mx)[mn,mx]=[mx,mn];
 const L=window.daLuu||(window.daLuu={}),gl=(t)=>{if(L[k+t[0]]!==t){L[k+t[0]]=t;gui(t)}};if(tm!=v[1])gl('t '+k+' '+tm);if(mn!=v[3]||mx!=v[4])gl('l '+k+' '+mn+' '+mx);
 sua=false;$('#nluu').disabled=$('#nhuy').disabled=true;$('#cluu').innerHTML='<b style=color:#1a7f37>✔ Đã lưu: '+mn+'–'+mx+'°, trim '+tm+'°</b>'}
function capNhat(k){const v=s.k[k],tr=$('#tr'+k);if(!tr)return;tr.min=v[3];tr.max=v[4];tr.value=v[0];
 $('#so'+k).textContent=v[6]?'thả':v[0]+'°';$('#kh'+k).classList.toggle('tha',!!v[6]);
 const c=Math.floor(k/3),l=$('#sv'+c);if(l){const g=[[-1,-1],[1,-1],[1,1],[-1,1]][c],a=(s.k[c*3][0]-90)*Math.PI/180*(c%2?-1:1)*(c<2?1:-1);
  const x0=+l.getAttribute('x1'),y0=+l.getAttribute('y1'),dx=38*g[0],dy=38*g[1],x=x0+dx*Math.cos(a)-dy*Math.sin(a),y=y0+dx*Math.sin(a)+dy*Math.cos(a);
  l.setAttribute('x2',x);l.setAttribute('y2',y);$('#sc'+c).setAttribute('cx',x);$('#sc'+c).setAttribute('cy',y);$('#st'+c).setAttribute('x',x);$('#st'+c).setAttribute('y',y);
  $('#sc'+c).setAttribute('fill',c==Math.floor(chon/3)?'#ddf4ff':'#fff')}
 if(Math.floor(k/3)==Math.floor(chon/3))veNgang();if(k==chon)veChinh()}
function veNgang(){const c=Math.floor(chon/3),d=s.k[c*3+1][0],g=s.k[c*3+2][0],r=Math.PI/180,L1=38,L2=46;
 const a1=(d-90)*r,a2=a1-(180-g)*r,x1=100+L1*Math.cos(a1),y1=90-L1*Math.sin(a1),x2=x1+L2*Math.cos(a2),y2=y1-L2*Math.sin(a2);
 const A=(id,o)=>{const e=$(id);for(const n in o)e.setAttribute(n,o[n])};
 A('#nd',{x2:x1,y2:y1});A('#ng',{x1:x1,y1:y1,x2:x2,y2:y2});A('#nkh',{cx:x1,cy:y1});A('#nmu',{cx:x2,cy:y2});
 $('#tnd').textContent=d+'°';$('#tng').textContent=g+'°';$('#tnn').textContent='Chân '+(c+1)+' nhìn ngang (đùi, gối)'}
function capNhatHet(){if(!$('#tr0'))return ve();s.k.forEach((v,k)=>capNhat(k));
 $('#tt').textContent=s.pca?(s.oe?'Servo đang bật':'Servo đang tắt (OE)'):'KHÔNG thấy PCA9685';
 $('#pin').textContent=s.pin>1?s.pin.toFixed(2)+' V':'chưa nối';$('#pin').style.color=s.pin>1&&s.pin<6.6?'#cf222e':'';
 const n=$('#nutOE');n.textContent=s.oe?'Tắt servo':'Bật servo';n.className=s.oe?'':'bat'}
function chonK(k){chon=k;localStorage.chon=k;document.querySelectorAll('.khop').forEach(e=>e.classList.remove('chon'));const e=$('#kh'+k);if(e)e.classList.add('chon');if(s.k.length)for(let c=0;c<4;c++)capNhat(c*3);veNgang();veChinh()}
function thaHet(){cho={};gui('x -1')}
addEventListener('keydown',e=>{if(e.target.tagName=='INPUT'&&e.target.type!='range')return;const b=e.shiftKey?5:1;
 if(e.key=='ArrowRight'||e.key=='ArrowLeft'){datGoc(chon,s.k[chon][0]+(e.key=='ArrowRight'?b:-b));e.preventDefault()}
 else if(e.key=='ArrowUp'){chonK((chon+11)%12);e.preventDefault()}else if(e.key=='ArrowDown'){chonK((chon+1)%12);e.preventDefault()}
 else if(e.key>='1'&&e.key<='4')chonK((e.key-1)*3+chon%3);else if(e.key==' '){gui('s');e.preventDefault()}else if(e.key=='Escape')thaHet()});
function bang(k){const e=$('#bg');if(!e)return;const T=['Hông','Đùi','Gối'];
 if(!e.children.length)e.innerHTML=[0,1,2,3].map(c=>`<div class=bc><b>Chân ${c+1}</b>${[0,1,2].map(j=>{const i=c*3+j;return `<div class=br id=bg${i}><span>${T[j]}</span><i><u></u></i><em></em><small></small></div>`}).join('')}</div>`).join('');
 const v=s.k[k],d=$('#bg'+k);if(!v||!d)return;const g=gocNhan[k]??v[0],gu=guiK[k]||0,nh=nhanK[k]||0;
 d.querySelector('u').style.width=g/180*100+'%';d.querySelector('em').textContent=g+'°';
 d.querySelector('small').textContent=gu?(nh==gu?'✔ '+nh:nh+'/'+gu):'';d.className='br'+(gu&&nh<gu?' lech':'')+(gu?' moi':'');
 clearTimeout(d.t);d.t=setTimeout(()=>d.classList.remove('moi'),400)}
function tab(i){document.body.classList.toggle('tsv',i==1);$('#t1').classList.toggle('on',i==0);$('#t2').classList.toggle('on',i==1);location.hash=i?'servo':'';localStorage.tab=i}
if(location.hash=='#servo'||(location.hash==''&&localStorage.tab=='1'))tab(1);
function themLog(t){const m=t[0],pre=$('#lg'),sp=document.createElement('div');sp.className='l'+m;sp.textContent=t.slice(1);pre.appendChild(sp);
 while(pre.childNodes.length>400)pre.removeChild(pre.firstChild);if($('#tu').checked)pre.scrollTop=pre.scrollHeight}
function taiLog(){const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([$('#lg').innerText]));a.download='nhat-ky-robot-nhen.txt';a.click()}
function thanhBar(id,pt,mau){const b=$(id);b.className='bar '+(mau||'');b.firstChild.style.width=Math.max(0,Math.min(100,pt))+'%'}
function hai(id,v,max){const b=$(id),p=Math.max(-1,Math.min(1,v/max))*50;b.firstChild.style.left=(p<0?50+p:50)+'%';b.firstChild.style.width=Math.abs(p)+'%'}
function kiemTra(){const k=s.kt;if(!k)return;const hx=a=>'0x'+a.toString(16).toUpperCase().padStart(2,'0');
 const muc=(ok,t,ct,canh)=>`<li><span class="i ${ok?'xanh':canh?'vang':'dod'}">${ok?'✔':canh?'⚠':'✘'}</span><span class=c1>${t}</span><span class=c2>${ct}</span></li>`;
 $('#ds').innerHTML=muc(1,'ESP32 chạy','RAM trống '+(k.heap/1024).toFixed(0)+' KB')+
  muc(k.rssi<0,'Wi-Fi',k.ip+' · '+k.rssi+' dBm')+
  muc(k.i2c.length,'I2C (IO21 SDA, IO22 SCL)',k.i2c.length?k.i2c.map(hx).join(', '):'không thấy thiết bị')+
  muc(s.pca,'PCA9685 0x40',s.pca?'sẵn sàng':'chưa nối',1)+
  muc(k.mpu,'MPU6050 0x68',k.mpu?'WHO_AM_I '+hx(k.id):'chưa nối',1)+
  muc(s.pin>6.6,'Pin qua IO36',s.pin>1?s.pin.toFixed(2)+' V':'chưa nối',s.pin<=1);
 $('#vp').textContent=s.pin>1?s.pin.toFixed(2)+' V · '+Math.round((s.pin-6)/2.4*100)+'%':'chưa nối';
 thanhBar('#bp',(s.pin-6)/2.4*100,s.pin<6.6?'r':s.pin<7.2?'v':'g');
 $('#vm').textContent=(k.mv/1000).toFixed(3)+' V';thanhBar('#bm',k.mv/3300*100,k.mv>2200?'r':'g');
 const r=Math.round((k.rssi+90)/60*100);$('#vr').textContent=k.rssi+' dBm · '+(k.rssi>-60?'mạnh':k.rssi>-75?'được':'yếu');thanhBar('#br',r,k.rssi>-60?'g':k.rssi>-75?'v':'r');
 $('#vh').textContent=(k.heap/1024).toFixed(0)+' KB';thanhBar('#bh',k.heap/320000*100);
 const u=k.up;$('#vu').textContent=Math.floor(u/3600)+' giờ '+Math.floor(u%3600/60)+' phút '+u%60+' giây';
 $('#oe').textContent='Hiện tại: '+(s.oe?'LOW (bật xung)':'HIGH (tắt xung)');
 if(k.mpu){const m=k.m,g=m.slice(0,3).map(v=>v/16384),w=m.slice(4).map(v=>v/131),t=m[3]/340+36.53;
  const roll=Math.atan2(g[1],g[2])*57.3,pitch=Math.atan2(-g[0],Math.hypot(g[1],g[2]))*57.3;
  if(!$('#ax'))$('#mp').innerHTML=['ax','ay','az'].map((n,i)=>`<div class=nhan><span>Gia tốc ${'XYZ'[i]}</span><b id=v${n}></b></div><div class="bar hai" id=${n}><i></i></div>`).join('')+
   ['gx','gy','gz'].map((n,i)=>`<div class=nhan><span>Quay ${'XYZ'[i]}</span><b id=v${n}></b></div><div class="bar hai" id=${n}><i></i></div>`).join('')+
   '<div class=nhan><span>Nghiêng (roll / pitch)</span><b id=vng></b></div><div class=nhan><span>Nhiệt độ chip</span><b id=vt></b></div><p class=meo>Đặt nằm phẳng: Z ≈ +1 g, X/Y ≈ 0. Nghiêng mạch để thấy thanh chạy.</p>';
  ['ax','ay','az'].forEach((n,i)=>{$('#v'+n).textContent=g[i].toFixed(2)+' g';hai('#'+n,g[i],2)});
  ['gx','gy','gz'].forEach((n,i)=>{$('#v'+n).textContent=w[i].toFixed(0)+' °/s';hai('#'+n,w[i],250)});
  $('#vng').textContent=roll.toFixed(1)+'° / '+pitch.toFixed(1)+'°';$('#vt').textContent=t.toFixed(1)+' °C'}else $('#mp').textContent='Chưa thấy MPU6050 (nối xong bấm "Quét lại I2C").'}
mo();
</script>)HTML";
