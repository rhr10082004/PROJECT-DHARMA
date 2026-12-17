import { useEffect, useMemo, useRef } from "react";
import { useFrame, useThree } from "@react-three/fiber";
import * as THREE from "three";
import { useGameStore } from "@/game/store";
import { currentBeat } from "@/content/story";
import {target,scoreShot} from "@/game/travel";
import {trialClock} from "./clock";
import { arrowModel } from "./Regalia";

export function LotusTarget(){
  return <group>
    {[-1,1].map(s=><mesh key={s} castShadow position={[s*.29,.68,-.12]} rotation-z={s*.25}>
      <cylinderGeometry args={[.05,.072,1.55,8]}/><meshStandardMaterial color="#633416"/>
    </mesh>)}
    <group position-y={1.42}>
      {["#6f381a","#e4b85c","#a3321a","#ffc349"].map((color,i)=>
        <mesh key={color} castShadow rotation-x={Math.PI/2} position-z={i*.047}>
          <cylinderGeometry args={[.86-i*.2,.86-i*.2,.08,48]}/><meshStandardMaterial color={color}/>
        </mesh>)}
      {Array.from({length:12},(_,i)=><group key={i} rotation-z={i*Math.PI/6}>
        <mesh position={[0,.46,.132]} scale={[.073,.18,.025]}><sphereGeometry args={[1,10,8]}/><meshStandardMaterial color="#ffe5b1"/></mesh>
      </group>)}
      <mesh position-z={.2}><sphereGeometry args={[.124,16,12]}/><meshStandardMaterial color="#faad2c" emissive="#cf4c10"/></mesh>
    </group>
  </group>;
}

export function Archery({setDraw,releasePose,player,enemy,opening}:{
  releasePose:()=>THREE.Vector3;
  setDraw:(power:number)=>void;player:THREE.Vector3;enemy:THREE.Vector3;opening:boolean
}){
  const {camera}=useThree();
  const drawing=useRef<{start:number;key:boolean}|null>(null);
  const impact=useRef(0);
  const flight=useRef<{start:THREE.Vector3;end:THREE.Vector3;time:number;duration:number;power:number;scene:string}|null>(null);
  const arrow=useMemo(()=>arrowModel(),[]);
  const model=useRef<THREE.Group>(null);
  const trail=useRef<THREE.Mesh>(null);
  const {chapter,storyStep,weapon,menuOpen,line}=useGameStore();
  useEffect(()=>{
    const state=useGameStore.getState;
    function cancel(){
      drawing.current=null;setDraw(0);
      document.documentElement.style.removeProperty("--bow-power");
    }
    function begin(e:KeyboardEvent|MouseEvent){
      const s=state();
      if(opening||s.menuOpen||s.line>=0||(s.travel.away===null&&(s.storyFinished||s.chapter===7))||s.weapon!=="Bow"||flight.current||drawing.current!==null)return;
      if(e instanceof KeyboardEvent){
        if(e.repeat||e.code!=="KeyX")return;
      }else if(e.button!==0||(!(e.target instanceof HTMLCanvasElement)&&!document.pointerLockElement))return;
      if(s.stamina<10){s.setToast("Catch your breath");return;}
      drawing.current={start:performance.now(),key:e instanceof KeyboardEvent};
      setDraw(.01);
    }
    function release(e:KeyboardEvent|MouseEvent){
      if(e instanceof KeyboardEvent?e.code!=="KeyX":e.button!==0)return;
      if(!drawing.current||drawing.current.key!==(e instanceof KeyboardEvent))return;
      const s=state(),power=Math.min(1,(performance.now()-drawing.current.start)/780);
      cancel();
      if(s.menuOpen||s.line>=0||s.weapon!=="Bow"||s.stamina<10)return;
      const b=currentBeat(s.chapter,s.storyStep,s.decisions)!;
      const start=releasePose();
      if(start.distanceTo(player)>2.5||power<.15)start.copy(player).add(new THREE.Vector3(0,1.39,0));
      const focus=b.act==="fight"?enemy.clone().add(new THREE.Vector3(0,1.2,0)):new THREE.Vector3(b.x,1.42,b.z);
      const lock=s.travel.away===null&&(b.act==="archery"||b.act==="fight")&&s.targetLocked;
      const aim=lock?focus.clone().sub(start):camera.getWorldDirection(new THREE.Vector3()).multiplyScalar(15.6).add(camera.position).sub(start);
      if(s.trial){
        const [x,y,z]=target(s.trial.tier,trialClock.time);
        const direction=camera.getWorldDirection(new THREE.Vector3());
        const point=s.trial.tier===0?new THREE.Vector3(x,y,z):
          camera.position.clone().addScaledVector(direction,(z-camera.position.z)/Math.min(-.1,direction.z));
        aim.copy(point).sub(start);
        useGameStore.setState({trial:{...s.trial,shots:s.trial.shots+1}});
      }
      const range=8+power*25;
      const distance=lock||s.trial?Math.min(aim.length(),range):range;
      const end=start.clone().addScaledVector(aim.normalize(),distance);
      impact.current=0;
      flight.current={start,end,time:0,duration:.34+distance*.036,power,scene:s.chapter+"-"+s.storyStep};
      s.setStamina(s.stamina-10);
      window.dispatchEvent(new Event("game:twang"));
    }
    window.addEventListener("mousedown",begin);window.addEventListener("keydown",begin);
    window.addEventListener("mouseup",release);window.addEventListener("keyup",release);
    window.addEventListener("blur",cancel);
    return ()=>{
      cancel();
      window.removeEventListener("mousedown",begin);window.removeEventListener("keydown",begin);
      window.removeEventListener("mouseup",release);window.removeEventListener("keyup",release);
      window.removeEventListener("blur",cancel);
    };
  },[opening,chapter,storyStep,weapon,menuOpen,line,player,enemy,setDraw,releasePose,camera]);

  useFrame((_,delta)=>{
    if(!model.current||!trail.current||menuOpen)return;
    const s=useGameStore.getState(),b=currentBeat(chapter,storyStep,s.decisions)!;
    const marker=document.getElementById("aim-marker");
    if(marker){
      const locked=s.travel.away===null&&s.targetLocked&&(b.act==="archery"||b.act==="fight");
      const center=locked?(b.act==="fight"?enemy.clone().add(new THREE.Vector3(0,1.2,0)):new THREE.Vector3(b.x,1.42,b.z)).project(camera):new THREE.Vector3();
      if(s.trial?.tier===0)center.set(0,1.42,0).project(camera);
      marker.style.left=(50+50*center.x)+"%";
      marker.style.top=(50-50*center.y)+"%";
      marker.style.opacity=center.z>1||center.z< -1?"0":"1";
    }
    if(drawing.current!==null){
      const power=THREE.MathUtils.clamp((performance.now()-drawing.current.start)/780,.01,1);
      setDraw(power);
      document.documentElement.style.setProperty("--bow-power",String(power));
    }
    const f=flight.current;
    if(!f||f.scene!==chapter+"-"+storyStep||line>=0){
      model.current.visible=trail.current.visible=false;flight.current=null;impact.current=0;return;
    }
    if(impact.current>0){
      impact.current-=Math.min(.1,delta);
      if(impact.current<=0){
        flight.current=null;
        s.trigger("archery",b.x,b.z);
      }
      return;
    }
    const at=(t:number)=>{
      const p=f.start.clone().lerp(f.end,t);
      p.y+=.85*t*(1-t);
      return p;
    };
    const prev=at(f.time);
    f.time=Math.min(1,f.time+Math.min(.065,delta)/f.duration);
    const p=at(f.time);
    model.current.visible=true;
    model.current.position.copy(p);
    model.current.lookAt(at(f.time+.01));
    model.current.translateZ(-.8);
    trail.current.visible=true;
    trail.current.position.copy(model.current.position);
    trail.current.quaternion.copy(model.current.quaternion);
    trail.current.scale.z=Math.min(1.55,p.distanceTo(f.start)*.6);
    trail.current.translateZ(-trail.current.scale.z*.5);
    if(s.travel.away!==null){
      if(f.time<1&&p.y>0)return;
      flight.current=null;
      if(s.trial){
        const [x,y,z]=target(s.trial.tier,trialClock.time);
        const points=scoreShot(Math.hypot(p.x-x,p.y-y,p.z-z));
        if(points){
          useGameStore.setState({trial:{...s.trial,score:s.trial.score+points,hits:s.trial.hits+1}});
          window.dispatchEvent(new Event("game:bell"));
        }
        s.setToast(points?"+"+points+" • Lotus hit":"Miss • lead the moving target and draw longer");
      }
      return;
    }
    const center=b.act==="fight"?enemy.clone().add(new THREE.Vector3(0,1.15,0)):new THREE.Vector3(b.x,1.42,b.z);
    const nearest=new THREE.Line3(prev,p).closestPointToPoint(center,true,new THREE.Vector3());
    const hit=nearest.distanceTo(center)<(b.act==="fight"?.73:.86);
    if(b.act==="archery"&&Math.abs(nearest.z-b.z)<.29&&Math.hypot(nearest.x-b.x,nearest.y-1.42)<.86){
      model.current.position.add(nearest.sub(p));
      impact.current=.72;
      trail.current.visible=false;
      window.dispatchEvent(new Event("game:bell"));
      return;
    }else if(hit&&b.act==="fight"){
      window.dispatchEvent(new CustomEvent("game:arrow-hit",{detail:Math.round(18+32*f.power)+s.level*2}));
    }else if(f.time<1&&p.y>0)return;
    else if(b.act==="archery"||b.act==="fight")s.setToast("Missed · L locks on · Hold longer for more range");
    flight.current=null;
  });
  return <>
    <group ref={model} visible={false}><primitive object={arrow}/></group>
    <mesh ref={trail} visible={false} scale={[.014,.014,1]}>
      <sphereGeometry args={[1,8,6]}/>
      <meshBasicMaterial transparent opacity={.68} depthWrite={false} color="#ffdf86" toneMapped={false}/>
    </mesh>
  </>;
}
