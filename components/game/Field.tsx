import {useFrame} from "@react-three/fiber";
import {useEffect,useRef,useState} from "react";
import * as THREE from "three";
import {useGameStore as game} from "@/game/store";
import {lands,bounds} from "@/game/lands";
import {sites,landOf,near,distance,rank,trials,marks,regions,medals,id,daily,target,type Travel} from "@/game/travel";
import {currentBeat,story} from "@/content/story";
import {quests} from "@/content/quests";
import {Human} from "./Human";
import {LotusTarget} from "./Archery";
import {heading,trialClock} from "./clock";
import "./field.css";
export {heading,trialClock};
export const free=(s:{travel:Travel})=>s.travel.away!==null;

function Range(){
 const ref=useRef<THREE.Group>(null);
 const tick=useRef(0);
 useFrame((_,dt)=>{
  const s=game.getState(),a=s.trial;
  if(!a||s.menuOpen)return;
  trialClock.time+=Math.min(dt,.25);
  ref.current?.position.set(...target(a.tier,trialClock.time));
  if(trialClock.time>=40){
    const result=rank(s.travel,a);
    game.setState({trial:null});
    s.reward(result.patch,result.xp,result.text);
  }else if(trialClock.time-tick.current>.15){
    tick.current=trialClock.time;
    game.setState({trial:{...a,elapsed:tick.current}});
  }
 });
 return <group ref={ref} position-y={-1.42}><group position-y={-1.42}><LotusTarget/></group></group>
}
export function Field(){
 const t=game(s=>s.travel),r=game(landOf),trial=game(s=>!!s.trial);
 const pos=game(s=>s.position);
 if(trial)return <Range/>;
 return <group key={r}>{sites[r].map(o=>t.found.includes(o.key)?null:
  <group key={o.key} position={[o.x,0,o.z]}>
    {o.kind==="guide"?<group rotation-y={Math.atan2(pos[0]-o.x,pos[2]-o.z)}>
      {distance(o,pos[0],pos[2])<19&&<Human role={o.slot===0?r===3?"hanuman":"sage":"brother"}/>}
      <mesh position-y={2.24}><octahedronGeometry args={[.12]}/><meshBasicMaterial color={t.done.includes(o.key)?"#6fb492":"#ffbf45"}/></mesh>
    </group>:o.kind==="road"?<>
     {[-1,1].map(sign=><group key={sign} position-x={sign*1.25}>
      <mesh position-y={1.8}><cylinderGeometry args={[.035,.08,3.6,12]}/><meshStandardMaterial color="#9e6732"/></mesh>
      <mesh position={[sign*.32,3,0]}><planeGeometry args={[.65,1]}/><meshStandardMaterial side={THREE.DoubleSide} color="#d4551a"/></mesh>
     </group>)}
     <mesh rotation-x={-Math.PI/2} position-y={.13}><ringGeometry args={[1,1.07,36]}/><meshBasicMaterial color="#7cffe4"/></mesh>
    </>:<group position-y={.45}>
     <mesh rotation-x={Math.PI/2}><torusGeometry args={[.22,.034,8,24]}/><meshStandardMaterial color="#ffa634" metalness={.8} roughness={.24}/></mesh>
     {Array.from({length:8},(_,i)=><mesh key={i} position={[Math.cos(i*.785)*.13,0,Math.sin(i*.785)*.13]} rotation-y={-i*.785} scale={[.16,.055,.065]}><sphereGeometry args={[1,8,6]}/><meshStandardMaterial color="#ffce72" emissive="#b95910"/></mesh>)}
     <mesh><octahedronGeometry args={[.1]}/><meshBasicMaterial color="#fffaca"/></mesh>
    </group>}
  </group>)}</group>
}
const tabs=["Atlas","Journal","Inventory","Honours","Archery"];
function press(code:string,down:boolean){
 window.dispatchEvent(new KeyboardEvent(down?"keydown":"keyup",{code,cancelable:true}));
}
function Touch(){
 const drag=useRef<[number,number]|null>(null);
 return <div className="touchpad">
  <div className="touch-look" onPointerDown={e=>{e.currentTarget.setPointerCapture(e.pointerId);drag.current=[e.clientX,e.clientY]}}
   onPointerMove={e=>{if(drag.current){window.dispatchEvent(new CustomEvent("field:look",{detail:[e.clientX-drag.current[0],e.clientY-drag.current[1]]}));drag.current=[e.clientX,e.clientY]}}}
   onLostPointerCapture={()=>drag.current=null}/>
  {[["KeyW","↑"],["KeyA","←"],["KeyS","↓"],["KeyD","→"],["ShiftLeft","Run"],["Space","Jump"],["KeyE","Use"],["KeyB","Gear"],["KeyX","Draw"],["KeyF","Guard"],["KeyL","Lock"],["KeyQ","Roll"],["KeyR","Heal"],["Attack","Hit"]].map(([code,label])=>
   <button key={code} onPointerDown={e=>{
    e.currentTarget.setPointerCapture(e.pointerId);
    if(code==="Attack")document.querySelector("canvas")?.dispatchEvent(new MouseEvent("mousedown",{bubbles:true}));
    else press(code,true);
   }} onLostPointerCapture={()=>press(code,false)}>{label}</button>)}
 </div>
}
export function FieldUI(){
 const s=game(),t=s.travel,r=landOf(s),[x,,z]=s.position,a=s.trial;
 const [page,setPage]=useState("");
 const unlocked=t.visited.includes(r)?t.visited:[...t.visited,r];
 const beat=currentBeat(s.chapter,s.storyStep,s.decisions)!;
 const objective=!free(s)&&!s.storyFinished;
 const place=near(r,t,x,z);
 const prompt=place&&(!objective||(!["guard","fight","archery"].includes(beat.act)&&Math.hypot(x-beat.x,z-beat.z)>2.75));
 const known=sites[r].filter(o=>o.kind!=="relic"||t.seen.includes(o.key)||t.active.includes(id(r,o.slot-2)));
 const [w,d]=bounds(r);
 const open=(name:string)=>{setPage(name);game.setState({menuOpen:true})};
 const close=()=>{setPage("");game.setState({menuOpen:false})};
 useEffect(()=>{
  const key=(e:KeyboardEvent)=>{
   if(e.repeat)return;
   if(e.code==="Escape"){setPage("");return}
   if(game.getState().menuOpen||game.getState().trial)return;
   const tab=["KeyM","KeyJ","KeyI","KeyP","KeyY"].indexOf(e.code);
   if(tab>=0)open(tabs[tab]);
  };
  window.addEventListener("keydown",key);
  return ()=>window.removeEventListener("keydown",key);
 },[]);
 useEffect(()=>{
  if(a||s.menuOpen)return;
  if(!t.visited.includes(r)){s.reward({visited:[...t.visited,r]},0,'');return}
  const seen=sites[r].filter(o=>distance(o,x,z)<4&&!t.seen.includes(o.key)).map(o=>o.key);
  if(seen.length)s.reward({seen:[...t.seen,...seen]},5*seen.length,"Discovered "+sites[r].find(o=>o.key===seen[0])?.name);
 },[a,r,x,z,t,s]);
 useEffect(()=>{
  const save=()=>{
   const state=game.getState();
   if(!state.trial&&state.line<0&&state.health>0)state.checkpoint();
  };
  const interval=setInterval(save,12000);
  window.addEventListener("pagehide",save);
  return ()=>{clearInterval(interval);window.removeEventListener("pagehide",save)};
 },[]);
 function map(large:boolean){
  return <svg viewBox={`0 0 ${w*2} ${d*2}`} aria-label="Local map" className={large?"atlas":"radar"}>
   <g transform={`translate(${w},${d})`}>
    <path d={`M0 ${d} V${-d} M${-w} 0 H${w}`} stroke="#fae4b547" strokeWidth=".25"/>
    {r===0?[-10,6].map(left=><rect key={left} x={left} y={-7} width={4} height={16} fill="#387678"/>):
     r===4?<path d="M-28 -17H28V11H-28Z M-4 -17V11H4V-17Z" fillRule="evenodd" fill="#387678"/>:
     <path d="M-22 -29 L-14 16" stroke="#387678" strokeWidth="4"/>}
    {known.filter(o=>!t.found.includes(o.key)).map(o=><circle key={o.key} cx={o.x} cy={o.z} r={w*.047} fill={o.kind==="road"?"#72edc0":o.kind==="guide"?"#ffbe50":"#ef9af2"}><title>{o.name}</title></circle>)}
    {objective&&<rect x={beat.x-.7} y={beat.z-.7} width={1.4} height={1.4} fill="#ff6337"/>}
    <path transform={`translate(${x},${z}) rotate(${-heading.yaw*180/Math.PI}) scale(${w/14})`} d="M0 -1.8L1 1L0 .55L-1 1Z" fill="white"/>
   </g></svg>
 }
 const guide=sites[r].find(o=>t.active.includes(o.key));
 const goal=guide&&!t.found.includes(id(r,guide.slot+2))?sites[r][guide.slot+2]:guide??sites[r][6];
 const travel=(n:number|null)=>{setPage("");s.visit(n)};
 if(s.menuOpen&&!page)return null;
 if(s.menuOpen)return <div className="codex"><section role="dialog" aria-label="Journey book">
  <header><span>RAMAYANA　 /　 {lands[r]}　 ·　 Lv {s.level}　 ·　 {s.xp} XP</span><button onClick={close}>Resume ×</button></header>
  <nav>{tabs.map(name=><button key={name} aria-pressed={page===name} onClick={()=>setPage(name)}>{name}</button>)}</nav>
  {free(s)&&<button onClick={()=>travel(null)}>Return to story • Chapter {s.chapter}</button>}
  {page==="Atlas"&&<div className="spread">{map(true)}<div><h2>{lands[r]}</h2>
   <p>North ↑　White • you　 Amber • travellers　 Violet • relics　 Green • road　 Red • story</p>
   {known.filter(o=>!t.found.includes(o.key)).map(o=><p key={o.key}>{o.name}　{Math.ceil(distance(o,x,z))} m　{o.x<x?"W":"E"} {o.z<z?"N":"S"}</p>)}
   <h3>Fast travel　{unlocked.length} / 6</h3><p>Walk through a flagged gate and press E to discover the next region.</p>
   {t.visited.map(i=><button key={i} onClick={()=>travel(i)}>{lands[i]} • roam</button>)}</div></div>}
  {page==="Journal"&&<>
   <h2>{quests[s.chapter-1].title}</h2><p>Main story　{beat.title}　 {s.storyStep} / {story[s.chapter-1].length} • 120 XP per chapter</p>
   <h3>Travellers • 80 XP each</h3>
   {t.visited.map(n=>[0,1].map(i=>{
    const k=id(n,i),has=t.found.includes(id(n,i+2));
    return <article key={k}><b>{regions[n][6+i]}</b>　{lands[n]} • {regions[n][i]}<p>{t.done.includes(k)?"Completed":t.active.includes(k)?has?"Return to "+regions[n][i]:"Active • Recover "+regions[n][2+i]:"Available • Speak with "+regions[n][i]}</p></article>
   }))}
   <h3>Exploration • {t.found.length} / 24</h3><p>Find each lotus relic for 25 XP. Four await in every region.</p>
   <p>Daily • Land three arrows in one round　{t.done.includes(daily())?"Complete":"100 XP"}</p>
   {quests.filter(q=>s.completedQuests.includes(q.id)).map(q=><p key={q.id}>✓ {q.title}</p>)}</>}
  {page==="Inventory"&&<>
   <h2>Rama’s pack</h2><p>Lv {s.level}　{200-s.xp%200} XP to next level　•　{t.hits} hits in {t.shots} shots　•　{ s.defeated } duels won</p>
   <p>{s.inventory.join(" • ")}　{ s.healingDraughts } draughts remaining</p>
   <button onClick={()=>s.setWeapon(s.weapon==="Sword"?"Bow":"Sword")}>Equipped • {s.weapon}　Switch</button>
   <h3>Bow finish</h3>{(["Teak","Jade","Sun gold"] as const).map((name,i)=><button key={name} disabled={i>0&&!t.done.includes("trial-"+(i===1?0:2))} onClick={()=>s.reward({finish:name},0,"")}>{name===t.finish?"✓ ":""}{name}</button>)}
   <p>Win Lotus for Jade and Horizon for Sun gold. Bow mastery adds {s.level*2} damage.</p>
   <h3>Recovered relics</h3>{t.found.map(k=>{const [n,i]=k.split("-").map(Number);return <details key={k}><summary>{regions[n]?.[i]}</summary>From {lands[n]} • {i<4?regions[n]?.[6+i-2]:"Explorer collection"} • 25 XP</details>})}</>}
  {page==="Honours"&&<><h2>Honours</h2>{medals(t,s.completedQuests.length,s.chapter>1||s.storyStep>0).map(([name,n,max])=><article key={name}>{n>=max?"✦ ":"◇ "}{name}　{Math.min(n,max)} / {max}<progress value={n} max={max}/></article>)}</>}
  {page==="Archery"&&<><h2>The lotus range</h2><p>40 seconds • 10 / 20 / 30 points by accuracy. Hold X or left mouse to draw, release to fire. The still target auto-aims. Lead moving targets with the mouse or arrow keys. Each first win grants 100 XP.</p>
   {trials.map((name,i)=><article key={name}><button onClick={()=>{
     trialClock.time=0;travel(0);
     game.setState({weapon:"Bow",stamina:100,trial:{tier:i,elapsed:0,score:0,hits:0,shots:0}});
   }}>Start {name}</button>　{[8,14,21][i]} m • {marks[i]} to win {t.done.includes("trial-"+i)?"✓":""}<p>Local best five　{t.scores[i].join("　")||"No scores yet"}</p></article>)}</>}
 </section></div>;
 return <>
  {a?<div className="round">{trials[a.tier]}　{Math.ceil(40-a.elapsed)} s　{a.score} pts　{a.hits}/{a.shots} <button onClick={()=>game.setState({trial:null})}>Leave</button></div>:
  <><button className="field-map" onClick={()=>open("Atlas")} aria-label="Open atlas">{map(false)}<span>N ↑　{lands[r]}</span><progress value={s.xp%200} max={200}/><span>Lv {s.level}　{ s.xp } XP</span></button>
   <div className="tools">{tabs.slice(1).map(name=><button key={name} onClick={()=>open(name)}>{name}</button>)}</div>
   {free(s)&&<div className="story-task"><small>{lands[r]} • Free travel</small><strong>{goal.name}</strong><span>{Math.ceil(distance(goal,x,z))} m　{goal.z<z?"North":"South"} {goal.x<x?"west":"east"}</span><button className="walk-to" onClick={()=>travel(null)}>Return to story</button></div>}
   {prompt&&place&&<button className="field-prompt" onClick={()=>{press("KeyE",true);press("KeyE",false)}}>E　{place.kind==="guide"?"Talk to ":place.kind==="relic"?"Collect ":""}{place.name}</button>}</>}
  <Touch/>
 </>
}
