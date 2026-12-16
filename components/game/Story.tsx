import { useRef } from "react";
import "./story.css";
import { useFrame } from "@react-three/fiber";
import * as THREE from "three";
import { useGameStore } from "@/game/store";
import { currentBeat, lampPromise, story, type Beat } from "@/content/story";
import { chapters } from "@/content/chapters";
import { Human } from "./Human";
import { LotusTarget } from "./Archery";

export const isDuel=(b:Beat)=>b.act==="guard"||b.act==="fight";

function Lamp({lit,glow=true}:{lit:boolean;glow?:boolean}){
  const flame=useRef<THREE.Group>(null);
  useFrame(({clock})=>{
    if(flame.current)flame.current.scale.y=1+.13*Math.sin(clock.elapsedTime*16)+.07*Math.cos(clock.elapsedTime*11);
  });
  return <>
    <mesh castShadow position-y={.32}><cylinderGeometry args={[.17,.35,.64,12]}/><meshStandardMaterial color="#735535"/></mesh>
    <mesh castShadow position-y={.72}><cylinderGeometry args={[.43,.17,.19,32]}/><meshStandardMaterial color="#cc883f" metalness={.72} roughness={.34}/></mesh>
    {lit&&<group ref={flame} position-y={.8}>
      <mesh position-y={.18}><sphereGeometry args={[.13,16,12]}/><meshBasicMaterial color="#ffb42f" toneMapped={false}/></mesh>
      <mesh position-y={.36}><coneGeometry args={[.115,.38,14]}/><meshBasicMaterial color="#ffda6b" toneMapped={false}/></mesh>
      {glow&&<pointLight position-y={.6} intensity={9} distance={5} color="#ff8f27"/>}
    </group>}
  </>;
}

export function StoryScene(){
  const s=useGameStore();
  const b=currentBeat(s.chapter,s.storyStep,s.decisions)!;
  const actor=useRef<THREE.Group>(null);
  const ring=useRef<THREE.Mesh>(null);
  useFrame(({clock})=>{
    if(actor.current)actor.current.rotation.y=Math.atan2(s.position[0]-b.x,s.position[2]-b.z);
    if(ring.current)ring.current.scale.setScalar(1+.06*Math.sin(clock.elapsedTime*3));
  });
  if(s.storyFinished)return null;
  if(s.chapter===2&&s.storyStep===3)return <group position={[4,0,-6]}><Lamp lit/></group>;
  if(isDuel(b))return null;
  return <group position={[b.x,0,b.z]}>
    {b.act==="archery"&&<LotusTarget/>}
    {s.line<0&&<mesh ref={ring} rotation-x={-Math.PI/2} position-y={.035}>
      <ringGeometry args={[1.12,1.16,64]}/><meshBasicMaterial color="#ffda76" toneMapped={false} transparent opacity={.86}/>
    </mesh>}
    {b.act==="talk"&&<group ref={actor}>
      <Human role={b.speaker==="Vishwamitra"?"sage":b.speaker==="Janaka"?"king":b.speaker==="Lakshmana"?"brother":b.speaker==="Hanuman"?"hanuman":"rival"}/>
      {s.chapter===1&&s.storyStep===4&&<group position={[-1.3,0,-.15]} rotation-y={.45}><Human role="king"/></group>}
    </group>}
    {s.chapter===1&&s.storyStep===6&&<group ref={actor}><Human role="brother"/></group>}
    {s.chapter===1&&s.storyStep===6&&s.decisions.includes(lampPromise)&&<group position={[4,0,8]}><Lamp lit/></group>}
    {s.chapter===10&&s.storyStep===2&&Array.from({length:6},(_,i)=>[-1,1].map(side=>
      <group key={i+"-"+side} position={[10-2*i+side*1.5,0,10-2*i]}><Lamp lit glow={i%3===0}/></group>))}
    {(b.act==="light"||b.act==="offer")&&<Lamp lit={s.line>=0||b.act==="offer"}/>}
    {b.act==="take"&&s.line<0&&<group position-y={.57}>
      <mesh><torusGeometry args={[.24,.034,12,40]}/><meshStandardMaterial color="#ffc454" metalness={.68}/></mesh>
      <mesh><octahedronGeometry args={[.14]}/><meshStandardMaterial emissive="#c04715" color="#ffb22d"/></mesh>
    </group>}
    {b.act==="gate"&&[-1.36,1.36].map(x=><group key={x} position-x={x}><Lamp lit/></group>)}
    {b.act==="jump"&&<mesh position-y={.13}><boxGeometry args={[2,.25,1]}/><meshStandardMaterial color="#976546"/></mesh>}
  </group>;
}

export function StoryPanel(){
  const s=useGameStore();
  const b=currentBeat(s.chapter,s.storyStep,s.decisions)!;
  const [x,,z]=s.position;
  const distance=Math.hypot(x-b.x,z-b.z);
  const choose=b.choice&&s.line===1;
  if(s.menuOpen)return null;
  if(s.storyFinished)return <section className="story-end"><small>THE RETURN OF RAMA</small>
    <h1>The lamps of Ayodhya</h1><p>Ten chapters · {s.defeated} encounters · {s.xp} XP</p>
    <p>{s.decisions[0]}</p><button onClick={s.reset}>Begin again</button></section>;
  if(s.line>=0)return <section className="story-dialogue" aria-live="polite">
    <small>{s.line===1&&b.reply?.includes(": ")?b.reply.split(": ")[0]:b.speaker}</small>
    <p>{s.line===0?b.words:b.reply?.replace(/^[^:]{1,20}: /,"")}</p>
    {choose?b.choice!.map((label,i)=><button key={label} onClick={()=>s.respond(i===0?1:2)}>{i+1} · {label}</button>):
      <button onClick={()=>s.respond()}>E &nbsp; {s.line===0&&b.reply?"Continue":s.storyStep===story[s.chapter-1].length-1?"Finish chapter":"Next objective"} →</button>}
  </section>;
  const hint=b.act==="archery"?(s.weapon==="Sword"?"B · Equip bow":s.targetLocked?"Hold X or left click, then release":"L · Lock onto the lotus"):
    b.act==="guard"?"Hold F as he approaches":b.act==="fight"?(s.weapon==="Bow"?"L · Lock on / Hold X and release":"Click to strike · Right click for heavy"):distance<=2.75?
    b.act==="jump"?"Space · Leap":"E · "+({talk:"Speak",take:"Collect",light:"Light lamp",offer:"Offer",gate:"Depart"} as const)[b.act]:
    s.chapter===1&&s.storyStep===0?"Walk forward with W, then press E":
    Math.ceil(distance)+" m  ·  "+(Math.abs(b.z-z)>1.5?(b.z<z?"North ":"South "):"")+(Math.abs(b.x-x)>1.5?(b.x<x?"west":"east"):"");
  return <section className="story-task">
    <small>{s.chapter} / 10 &nbsp; {chapters[s.chapter-1].name}</small>
    <strong>{b.title}</strong><span>{hint}</span>
    {!isDuel(b)&&b.act!=="archery"&&<button type="button" className="walk-to" onClick={()=>window.dispatchEvent(new Event("game:guide"))}>
      {distance<=2.75&&b.act!=="jump"?"Interact":"Follow the path"} · G
    </button>}
    {isDuel(b)&&<progress max={100} value={s.enemyHealth}/>}
  </section>;
}
