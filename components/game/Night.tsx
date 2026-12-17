"use client";
import {Canvas,useFrame} from "@react-three/fiber";
import {useEffect,useMemo,useRef,useState} from "react";
import * as T from "three";
import Link from "next/link";
import {Defence,trajectory,total} from "@/game/night";
import {RoyalCourt} from "./RoyalCourt";
import {Festival} from "./Festival";
import {Horizon} from "./Horizon";
import {Human,motion} from "./Human";
import {arrowModel} from "./Regalia";
import {useSoundscape} from "./soundscape";
import "./night.css";

const start=()=>({match:new Defence(),x:0,y:0,charge:0,held:false,fire:false,pause:false,started:false,ready:false,flash:0});
type Session=ReturnType<typeof start>;
const summary=(s:Session)=>({lamps:s.match.lamps,score:s.match.score,streak:s.match.streak,hits:s.match.hits,
 wave:s.match.wave,incoming:s.match.launched>0,finished:s.match.finished,started:s.started,pause:s.pause,ready:s.ready});
function Battle({getSession,refresh}:{getSession:()=>Session;refresh:()=>void}){
 const body=useRef<T.Group>(null),pose=useRef(motion());
 const incoming=useRef<T.Group>(null),bolt=useRef<T.Group>(null),burst=useRef<T.Group>(null);
 const arrow=useMemo(()=>arrowModel(),[]);
 const flight=useRef({from:new T.Vector3(),to:new T.Vector3(),elapsed:1,hit:false});
 const sparks=useMemo(()=>Array.from({length:26},(_,i)=>[Math.cos(i*2.4),Math.sin(i*2.4),Math.sin(i*8)] as const),[]);
 useFrame(({camera,size},delta)=>{
   const s=getSession(),m=s.match,dt=Math.min(delta,.09);
   if(!s.ready){s.ready=true;refresh()}
   if(s.pause||m.finished)return;
   const aspect=size.width/size.height;
   const at=(x:number,y:number,z:number)=>{
    const ray=new T.Vector3(x,y,.5).unproject(camera).sub(camera.position);
    return ray.multiplyScalar((z-camera.position.z)/ray.z).add(camera.position);
   };
   camera.position.set(0,1.67,10.3);
   camera.lookAt(0,3.5,-10);
   camera.updateMatrixWorld();
   if(body.current){
     body.current.position.set(-Math.min(.96,.61*aspect),0,7.9);
     body.current.rotation.y=Math.PI-s.x*.44;
   }
   const p=pose.current;
   p.archer=true;p.aimPitch=-s.y*.32-.09;
   if(s.held)s.charge=Math.min(1,s.charge+dt*1.6);
   p.draw=s.held?.15+.85*s.charge:0;
   const cursor=document.getElementById("night-sight");
   if(cursor){
     cursor.style.left=(50+50*s.x)+"%";cursor.style.top=(50-50*s.y)+"%";
     cursor.style.setProperty("--draw",String(s.charge));
   }
   if(!s.started)return;
   const f=flight.current;
   if(s.fire){
     const hit=m.fire(s.x,s.y,aspect,s.charge);
     s.fire=false;s.charge=0;p.follow=.32;
     const dest=hit?trajectory(hit):{x:s.x,y:s.y,z:-16};
     f.from.copy(p.tip.lengthSq()>1?p.tip:new T.Vector3(-.6,1.4,7.8));
     f.to.copy(at(dest.x,dest.y,dest.z));f.elapsed=0;f.hit=!!hit;
     window.dispatchEvent(new Event("game:twang"));refresh();
   }
   if(bolt.current&&burst.current){
    f.elapsed+=dt;
    bolt.current.visible=f.elapsed<.19;
    bolt.current.position.lerpVectors(f.from,f.to,Math.min(1,f.elapsed/.19));
    bolt.current.lookAt(f.to);
    if(f.hit&&f.elapsed>=.19&&f.elapsed-dt<.19)window.dispatchEvent(new Event("game:bell"));
    burst.current.visible=f.hit&&f.elapsed>=.19&&f.elapsed<.58;
    burst.current.position.copy(f.to);
    burst.current.scale.setScalar(Math.max(.01,(f.elapsed-.19)*.19*(10.3-f.to.z)));
   }
   const lamps=m.lamps,wave=m.wave,launched=m.launched;
   m.advance(dt*(s.held&&s.charge<1?.45:1));
   if(lamps!==m.lamps){s.flash=.42;p.hit=.38}
   s.flash=Math.max(0,s.flash-dt);
   const flare=document.getElementById("night-flare");
   if(flare)flare.style.opacity=String(s.flash*2);
   if(lamps!==m.lamps||wave!==m.wave||launched!==m.launched||m.finished)refresh();
   incoming.current?.children.forEach((group,i)=>{
     const e=m.targets[i];group.visible=!!e;
     if(!e)return;
     const q=trajectory(e);
     group.position.copy(at(q.x,q.y,q.z));
     group.scale.setScalar((10.3-q.z)*(.039+.018*e.age/e.duration));
     group.rotation.z=e.age*1.8;
   });
 });
 return <>
  <Horizon kingdom evening/>
  <hemisphereLight intensity={.64} color="#9dbdfa" groundColor="#63412f"/>
  <directionalLight name="dharma-sun" position={[5,9,-11]} intensity={1}/>
  <pointLight position={[-1,2.4,8.8]} intensity={6} distance={5} color="#ffa955"/>
  <RoyalCourt/><Festival/>
  <group ref={body}><Human role="hero" state={pose}/></group>
  <group ref={incoming}>{[0,1,2,3,4].map(i=><group key={i} visible={false}>
   <mesh><icosahedronGeometry args={[.62,2]}/><meshBasicMaterial color="#fff9b9" toneMapped={false}/></mesh>
   {[.84,1.12,1.38].map((r,j)=><mesh key={r} rotation={[j*.43,0,j]}>
    <torusGeometry args={[r,.06,6,36,5]}/><meshBasicMaterial color={j?"#ffac31":"#ff4915"} toneMapped={false}/>
   </mesh>)}
   <mesh><sphereGeometry args={[1.45,16,12]}/><meshBasicMaterial color="#ff4a07" transparent opacity={.32} blending={T.AdditiveBlending} depthWrite={false}/></mesh>
   <mesh position-z={-2.1} rotation-x={-Math.PI/2}><coneGeometry args={[.77,4,9]}/><meshBasicMaterial color="#ff5d14" transparent opacity={.7}/></mesh>
  </group>)}</group>
  <group ref={bolt} visible={false}><primitive object={arrow}/><mesh position-z={-.6}><boxGeometry args={[.037,.037,2]}/><meshBasicMaterial color="#ffefa3" toneMapped={false}/></mesh></group>
  <group ref={burst} visible={false}>{sparks.map(([x,y,z],i)=><mesh key={i} position={[x,y,z]} rotation-z={i*2.4}>
    <boxGeometry args={[.14,.026,.023]}/><meshBasicMaterial color={i%2?"#fffad2":"#ff9216"} toneMapped={false}/>
  </mesh>)}</group>
 </>
}
export default function Night(){
 useSoundscape();
 const session=useRef<Session>(start());
 const [ui,setUI]=useState(()=>summary(start()));
 const [best,setBest]=useState(0);
 const refresh=()=>{
   const next=summary(session.current);
   if(next.finished){
    try{
     const n=Math.max(next.score,Number(localStorage.getItem("dharma-night"))||0);
     localStorage.setItem("dharma-night",String(n));setBest(n);
    }catch{setBest(next.score)}
   }
   setUI(next);
 };
 useEffect(()=>{
   function pause(){
    const s=session.current;
    if(!s.started||s.match.finished)return;
    s.held=false;s.charge=0;s.fire=false;s.pause=true;setUI(summary(s));
   }
   const key=(e:KeyboardEvent)=>{
     if(e.code==="Escape")pause();
   };
   window.addEventListener("blur",pause);window.addEventListener("keydown",key);
   return ()=>{window.removeEventListener("blur",pause);window.removeEventListener("keydown",key)};
 },[]);
 const aim=(e:React.PointerEvent)=>{
  const s=session.current,b=e.currentTarget.getBoundingClientRect();
  s.x=2*(e.clientX-b.left)/b.width-1;s.y=1-2*(e.clientY-b.top)/b.height;
 };
 const begin=()=>{
  const s=session.current;
  if(s.match.finished)session.current={...start(),ready:true,started:true};
  else{s.pause=false;s.started=true}
  refresh();
 };
 return <main className="night">
  <div className="night-field" onPointerMove={aim} onPointerDown={e=>{
    if(!e.isPrimary||e.button!==0||!ui.started||ui.pause||ui.finished)return;
    e.currentTarget.setPointerCapture(e.pointerId);aim(e);session.current.held=true;
  }} onPointerUp={e=>{
    if(!e.isPrimary||!session.current.held)return;
    aim(e);session.current.held=false;session.current.fire=true;
  }} onPointerCancel={()=>{session.current.held=false;session.current.charge=0}}>
   <Canvas dpr={[1,1.5]} camera={{fov:55,position:[0,1.67,10.3]}} gl={{antialias:true}}>
    <color attach="background" args={["#09101e"]}/><fogExp2 attach="fog" args={["#11233b",.025]}/>
    <Battle getSession={()=>session.current} refresh={refresh}/>
   </Canvas>
  </div>
  <div id="night-flare"/>
  {ui.started&&!ui.finished&&!ui.pause?<><header>
   <div><small>AYODHYA　 /　 WAVE {ui.wave+1} OF 3</small><div aria-label={ui.lamps+" lamps"}>{"◆ ".repeat(ui.lamps)}{"◇ ".repeat(5-ui.lamps)}</div></div>
   <div>{ui.score} <small>PTS　×{Math.min(4,Math.max(1,ui.streak))}</small> <button onClick={()=>{session.current.pause=true;session.current.held=false;session.current.charge=0;refresh()}}>Pause</button></div>
  </header><div id="night-sight"/><footer data-incoming={ui.incoming}>{ui.hits} / {total} intercepted</footer></>:<section>
   <small>AYODHYA　 ✦　 THE FESTIVAL OF LIGHTS</small>
   <h1>{ui.finished?ui.lamps?"Dawn breaks":"The lamps go dark":ui.pause?"Paused":"Night of Arrows"}</h1>
   <p>{ui.finished?ui.score+" points　·　Best "+best+"　·　"+ui.hits+" intercepted":"Protect the five lamps. Aim at the falling fire, hold to slow time and draw your bow, then release. Chain hits for up to four times the points."}</p>
   <button disabled={!ui.ready} onClick={begin}>{!ui.ready?"Lighting the court…":ui.finished?"Try again":ui.pause?"Resume":"Defend Ayodhya"}</button>
   <Link href="/">Return to title</Link>
  </section>}
 </main>
}
