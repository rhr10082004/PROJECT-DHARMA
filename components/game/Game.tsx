"use client";

import {landOf,near,interact,target} from "@/game/travel";
import {Field,FieldUI,free,heading as compass,trialClock} from "./Field";
import { walk,lands } from "@/game/lands";
import "./festival.css";
import Link from "next/link";
import { Festival } from "./Festival";
import { Canvas, useFrame, useThree } from "@react-three/fiber";
import { Environment } from "@react-three/drei";
import { Horizon } from "./Horizon";
import { useSoundscape } from "./soundscape";
import { RoyalCourt } from "./RoyalCourt";
import { useCallback, useEffect, useMemo, useRef, useState } from "react";
import * as THREE from "three";
import { Human, motion } from "./Human";
import { Archery } from "./Archery";
import { Courtyard } from "./Courtyard";
import { StoryPanel, StoryScene, isDuel } from "./Story";
import { currentBeat } from "@/content/story";
import { Grove, Shrine, useSurface } from "./Grove";
import { chapters, encyclopedia } from "@/content/chapters";
import { quests } from "@/content/quests";
import { useGameStore } from "@/game/store";
import { getCloudClient, syncProgress } from "@/lib/cloud-save";

const playerPosition = new THREE.Vector3(0, 0, 8);
const enemyPosition = new THREE.Vector3(0, 0, -5);
const playerCombat={blocking:false,dodgeUntil:0,parryUntil:0,verticalVelocity:0};
let comboWindowUntil=0;
let comboStep=0;


function createStreamTexture() {
  const canvas = document.createElement("canvas");
  canvas.width = 256;
  canvas.height = 512;
  const context = canvas.getContext("2d");
  if (!context) throw new Error("Could not create the stream texture.");
  const gradient = context.createLinearGradient(0, 0, canvas.width, canvas.height);
  gradient.addColorStop(0, "#355b57");
  gradient.addColorStop(0.5, "#a9c8b7");
  gradient.addColorStop(1, "#497b78");
  context.fillStyle = gradient;
  context.fillRect(0, 0, canvas.width, canvas.height);
  for (let i = 0; i < 85; i += 1) {
    const y = i * 7;
    context.strokeStyle = `rgba(218,239,222,${0.04 + (i % 5) * 0.018})`;
    context.lineWidth = i % 9 === 0 ? 2 : 1;
    context.beginPath();
    context.moveTo(0, y);
    context.bezierCurveTo(70, y - 10, 170, y + 10, canvas.width, y - 3);
    context.stroke();
  }
  const texture = new THREE.CanvasTexture(canvas);
  texture.wrapS = THREE.RepeatWrapping;
  texture.wrapT = THREE.RepeatWrapping;
  texture.colorSpace = THREE.SRGBColorSpace;
  texture.anisotropy = 8;
  return texture;
}

function Player({opening,entering,ready,finish}:{opening:boolean;entering:boolean;ready:()=>void;finish:()=>void}) {
  const started=useRef(false);
  const glide=useRef<number|null>(null);
  const pitch=useRef(0);
  const ref=useRef<THREE.Group>(null);
  const keys=useRef<Record<string,boolean>>({});
  const yaw=useRef(0);
  const positionSaveUntil=useRef(0);
  const walkingTo=useRef("");
  const pose=useRef(motion());
  const setDraw=useCallback((power:number)=>{pose.current.draw=power;},[]);
  const releasePose=useCallback(()=>{
    pose.current.follow=.51;
    return pose.current.tip.clone();
  },[]);
  const framing=useRef(0);
  const { camera }=useThree();
  const store=useGameStore();
  useEffect(()=>{
    if(!ref.current)return;
    ref.current.position.set(...store.position);
    playerPosition.set(...store.position);
  },[store.position]);
  useEffect(()=>{
    const look=(event:Event)=>{
      const [dx,dy]=(event as CustomEvent).detail;
      yaw.current-=dx*.006;
      pitch.current=THREE.MathUtils.clamp(pitch.current+dy*.006,-.28,.76);
    };
    const clear=()=>{keys.current={};playerCombat.blocking=false};
    window.addEventListener("field:look",look);
    window.addEventListener("blur",clear);
    const guide=()=>{
      if(free(store))return;
      const beat=currentBeat(store.chapter,store.storyStep,store.decisions);
      if(!beat||isDuel(beat)||beat.act==="archery"||store.menuOpen||store.line>=0||opening||store.storyFinished)return;
      const destination=store.chapter+"-"+store.storyStep;
      walkingTo.current=walkingTo.current===destination?"":destination;
    };
    window.addEventListener("game:guide",guide);
    const down=(e:KeyboardEvent)=>{
      if(e.repeat || (store.menuOpen && e.code!=="Escape"))return;
      if(opening)finish();
      if(store.storyFinished&&!free(store))return;
      if(store.line>=0){
        if(e.code==="KeyE"||e.code==="Enter")store.respond();
        if(e.code==="Digit1"||e.code==="Digit2")store.respond(e.code==="Digit1"?1:2);
        return;
      }
      keys.current[e.code]=true;
      if(store.trial&&e.code!=="Escape")return;
      if(e.code==="KeyG")guide();
      if(["KeyW","KeyS","KeyA","KeyD","KeyQ","KeyE","Escape"].includes(e.code))walkingTo.current="";
      if(e.code==="KeyC"){store.setCameraMode(store.cameraMode==="third"?"first":"third")}
      if(e.code==="Escape")store.toggleMenu();
      if(e.code==="KeyF")playerCombat.blocking=true;
      if(e.code==="KeyF")playerCombat.parryUntil=performance.now()+240;
      if(e.code==="KeyB"&&(store.chapter!==7||free(store)))store.setWeapon(store.weapon==="Bow"?"Sword":"Bow");
      if(e.code==="KeyL")store.toggleTargetLock();
      if(e.code==="KeyE"){
        const b=currentBeat(store.chapter,store.storyStep,store.decisions)!;
        const r=landOf(store),o=near(r,store.travel,playerPosition.x,playerPosition.z);
        if(o&&(free(store)||(!isDuel(b)&&b.act!=="archery"&&Math.hypot(playerPosition.x-b.x,playerPosition.z-b.z)>2.75))){
          store.setPosition([playerPosition.x,0,playerPosition.z]);
          if(o.kind==="road")store.visit((r+1)%6,true);
          else {
            const result=interact(store.travel,r,o);
            if(result)store.reward(result.patch,result.xp,result.text);
          }
          return;
        }
        if(free(store)){store.setToast("Approach a traveller, relic or gate");return;}
        if(!isDuel(b)&&b.act!=="jump"&&b.act!=="archery"){
          if(!store.trigger(b.act,playerPosition.x,playerPosition.z))store.setToast("Move closer to the gold circle");
        }
      }
      if(e.code==="KeyQ"&&store.stamina>=20){store.setStamina(store.stamina-20);pose.current.dodge=.6;playerCombat.dodgeUntil=performance.now()+600}
      if(e.code==="Space"&&playerCombat.verticalVelocity===0&&store.stamina>=12){
        store.setStamina(store.stamina-12);
        playerCombat.verticalVelocity=store.chapter===7?9:6;
      }
      if(e.code==="KeyR"&&store.healingDraughts>0&&store.health<100){pose.current.heal=1;store.useHealingDraught()}
    };
    const up=(e:KeyboardEvent)=>{keys.current[e.code]=false;if(e.code==="KeyF")playerCombat.blocking=false};
    const move=(e:MouseEvent)=>{
      if(document.pointerLockElement&&!store.menuOpen&&!opening&&store.line<0){
        yaw.current-=e.movementX*.002;
        pitch.current=THREE.MathUtils.clamp(pitch.current+e.movementY*.002,-.28,.76);
      }
    };
    const attack=(e:MouseEvent)=>{
      if(store.line>=0||store.storyFinished||(store.weapon==="Bow"&&store.chapter!==7))return;
      if(opening||store.menuOpen||(!(e.target instanceof HTMLCanvasElement)&&!document.pointerLockElement)||e.button===1)return;
      if(store.stamina<(e.button===2?24:15)){store.setToast("Catch your breath");return;}
      if(pose.current.strike>.12)return;
      pose.current.heavy=e.button===2;
      pose.current.side*=-1;
      pose.current.strike=e.button===2?.78:.46;
      if(e.button===0)window.dispatchEvent(new CustomEvent("game:attack",{detail:{heavy:false}}));
      if(e.button===2)window.dispatchEvent(new CustomEvent("game:attack",{detail:{heavy:true}}));
    };
    const context=(e:MouseEvent)=>e.preventDefault();
    window.addEventListener("keydown",down);window.addEventListener("keyup",up);window.addEventListener("mousemove",move);window.addEventListener("mousedown",attack);
    window.addEventListener("contextmenu",context);
    return()=>{window.removeEventListener("field:look",look);window.removeEventListener("blur",clear);window.removeEventListener("game:guide",guide);window.removeEventListener("keydown",down);window.removeEventListener("keyup",up);window.removeEventListener("mousemove",move);window.removeEventListener("mousedown",attack);window.removeEventListener("contextmenu",context)};
  },[store,opening,finish]);
  useFrame((_,delta)=>{
    if(!ref.current)return;
    if(store.menuOpen){keys.current={};playerCombat.blocking=false;walkingTo.current="";return;}
    if(!started.current){
      started.current=true;ready();
      if(window.matchMedia("(prefers-reduced-motion: reduce)").matches)finish();
    }
    if(opening){
      if(entering&&glide.current===null)glide.current=performance.now();
      const t=glide.current===null?0:Math.min(1,(performance.now()-glide.current)/3800);
      const ease=t*t*(3-2*t);
      camera.position.set(-6+7.2*ease,8.6-6.75*ease,12+.4*ease);
      camera.lookAt(0,4.6-3.27*ease,-18+26*ease);
      if(t===1)finish();
      return;
    }
    if(keys.current.ArrowUp)pitch.current=Math.max(-.28,pitch.current-delta*.55);
    if(keys.current.ArrowDown)pitch.current=Math.min(.76,pitch.current+delta*.55);
    compass.yaw=yaw.current;
    if(keys.current.ArrowLeft)yaw.current+=delta*1.9;
    if(keys.current.ArrowRight)yaw.current-=delta*1.9;
    if(store.line>=0||(store.storyFinished&&!free(store))){
      keys.current={};
      pose.current.speed=0;pose.current.guard=false;pose.current.air=false;
      playerCombat.blocking=false;playerCombat.verticalVelocity=0;
      const p=ref.current.position;
      p.y=0;
      const b=currentBeat(store.chapter,store.storyStep,store.decisions)!;
      const angle=Math.atan2(b.x-p.x,b.z-p.z);
      ref.current.rotation.y=angle;
      const focus=isDuel(b)?enemyPosition:new THREE.Vector3(b.x,0,b.z);
      const side=angle-Math.PI*.65;
      const eye=new THREE.Vector3(p.x+3.35*Math.sin(side),p.y+1.6,p.z+3.35*Math.cos(side));
      camera.position.lerp(eye,1-Math.exp(-7*delta));
      camera.lookAt((p.x+focus.x)/2,1,(p.z+focus.z)/2);
      return;
    }
    const objective=currentBeat(store.chapter,store.storyStep,store.decisions)!;
    let forward=(keys.current.KeyW?1:0)-(keys.current.KeyS?1:0);
    const side=(keys.current.KeyD?1:0)-(keys.current.KeyA?1:0);
    if(free(store))walkingTo.current="";
    if(walkingTo.current===store.chapter+"-"+store.storyStep){
      const p=ref.current.position;
      const x=objective.x-p.x,z=objective.z-p.z;
      const turn=Math.atan2(-x,-z)-yaw.current;
      const angle=Math.atan2(Math.sin(turn),Math.cos(turn));
      yaw.current+=angle*(1-Math.exp(-12*delta));
      if(Math.hypot(x,z)<1.9){
        walkingTo.current="";
        if(objective.act!=="jump"){
          store.setPosition([p.x,p.y,p.z]);
          store.trigger(objective.act,p.x,p.z);
          return;
        }
      }else if(Math.abs(angle)<.28)forward=1;
    }
    const running=keys.current.ShiftLeft&&forward>0&&store.stamina>0;
    const dodging=playerCombat.dodgeUntil>performance.now();
    delta=Math.min(delta,.08);
    const speed=(dodging?9:running?7:3.4)*delta/Math.max(1,Math.hypot(forward,side));
    const travel=dodging&&!side&&!forward?-1:forward;
    const dx=(-Math.sin(yaw.current)*travel+Math.cos(yaw.current)*side)*speed;
    const dz=(-Math.cos(yaw.current)*travel-Math.sin(yaw.current)*side)*speed;
    const p=ref.current.position;
    const [nx,nz]=store.trial?[0,8]:walk(p.x,p.z,dx,dz,landOf(store));
    p.x=nx;p.z=nz;
    playerCombat.verticalVelocity-=18*delta;
    ref.current.position.y=Math.max(0,ref.current.position.y+playerCombat.verticalVelocity*delta);
    if(ref.current.position.y===0&&playerCombat.verticalVelocity<0){
      if(pose.current.air&&!free(store)&&store.chapter===7)store.trigger("jump",ref.current.position.x,ref.current.position.z);
      playerCombat.verticalVelocity=0;
    }
    const focus=store.trial?new THREE.Vector3(...target(store.trial.tier,trialClock.time)):objective.act==="archery"?new THREE.Vector3(objective.x,0,objective.z):enemyPosition;
    const locked=store.trial?.tier===0||(!free(store)&&store.targetLocked)&&(objective.act==="archery"||isDuel(objective));
    const heading=locked?Math.atan2(focus.x-ref.current.position.x,focus.z-ref.current.position.z):yaw.current+Math.PI;
    const turn=heading-ref.current.rotation.y;
    ref.current.rotation.y+=Math.atan2(Math.sin(turn),Math.cos(turn))*(1-Math.exp(-19*delta));
    const tracking=pose.current.draw>0||pose.current.follow>0;
    framing.current=THREE.MathUtils.damp(framing.current,tracking?1:0,tracking?8:5,delta);
    pose.current.aimPitch=locked?Math.atan2(ref.current.position.y+.06,Math.max(1,ref.current.position.distanceTo(focus))):pitch.current;
    const stride=playerPosition.distanceTo(ref.current.position);
    if(stride>.001&&ref.current.position.y===0)
      window.dispatchEvent(new CustomEvent("game:stride",{detail:stride}));
    playerPosition.copy(ref.current.position);
    const now=performance.now();
    if(!store.trial&&now>=positionSaveUntil.current){
      positionSaveUntil.current=now+500;
      const p=ref.current.position;
      store.setPosition([p.x,p.y,p.z]);
    }
    if(store.trial){
      camera.position.lerp(new THREE.Vector3(1.1,1.72,10.5),1-Math.exp(-12*delta));
      camera.lookAt(-Math.sin(yaw.current)*15,1.42-15*Math.tan(pitch.current),8-Math.cos(yaw.current)*15);
    }
    if(running)store.setStamina(store.stamina-24*delta);
    else if(store.stamina<100)store.setStamina(store.stamina+12*delta);
    const position=ref.current.position;
    if(!store.trial){
    if(store.cameraMode==="third"&&keys.current.KeyV){
      camera.position.lerp(new THREE.Vector3(position.x-1.5,position.y+1.4,position.z-2.65),1-Math.exp(-13*delta));
      camera.lookAt(position.x,position.y+1.18,position.z);
    }else if(store.cameraMode==="third"){
      if(locked){
        const close=framing.current;
        const back=new THREE.Vector3(-Math.sin(heading),0,-Math.cos(heading));
        const across=new THREE.Vector3(back.z,0,-back.x);
        const eye=position.clone().addScaledVector(back,4.2-2.55*close).addScaledVector(across,1.45+1.12*close);
        eye.y+=1.78-.19*close;
        camera.position.lerp(eye,1-Math.exp(-14*delta));
        const mid=position.clone().addScaledVector(back,-1.85);
        mid.y+=1.22;
        camera.lookAt(focus.clone().setY(1.42).lerp(mid,close));
      }else if(framing.current>.01){
        const direction=new THREE.Vector3(-Math.sin(yaw.current),0,-Math.cos(yaw.current));
        const shoulder=new THREE.Vector3(Math.cos(yaw.current),0,-Math.sin(yaw.current));
        const aim=position.clone().add(new THREE.Vector3(0,1.39,0)).addScaledVector(direction,13);
        aim.y-=13*Math.tan(pitch.current);
        const eye=position.clone().addScaledVector(direction,-2.6).addScaledVector(shoulder,1.15);
        eye.y+=1.65;
        camera.position.lerp(eye,1-Math.exp(-12*delta));
        camera.lookAt(new THREE.Vector3(position.x,position.y+1.33,position.z).lerp(aim,framing.current));
      }else{
        const distance=4.4*Math.cos(pitch.current);
        const shoulder=1.2;
        camera.position.lerp(new THREE.Vector3(
          position.x+distance*Math.sin(yaw.current)+shoulder*Math.cos(yaw.current),
          position.y+1.85+4.4*Math.sin(pitch.current),
          position.z+distance*Math.cos(yaw.current)-shoulder*Math.sin(yaw.current),
        ),1-Math.exp(-10*delta));
        camera.lookAt(position.x,position.y+1.33,position.z);
      }
    }else{
      camera.position.lerp(new THREE.Vector3(position.x,position.y+1.68,position.z),1-Math.exp(-17*delta));
      if(locked)camera.lookAt(focus.x,1.42,focus.z);
      else camera.lookAt(position.x-Math.sin(yaw.current)*10,position.y+1.68-10*Math.tan(pitch.current),position.z-Math.cos(yaw.current)*10);
    }
    }
    pose.current.speed=running?1.38:forward||side?1:0;
    pose.current.guard=playerCombat.blocking;
    pose.current.air=position.y>.01;
  });
  return <><Archery setDraw={setDraw} releasePose={releasePose} player={playerPosition} enemy={enemyPosition} opening={opening}/>
  <group ref={ref} position={[0,0,8]} visible={store.cameraMode==="third"||store.line>=0}>
    <Human role={store.chapter===7&&!free(store)?"hanuman":"hero"} state={pose}/>
  </group></>;
}

function Lakshmana(){
  const body=useRef<THREE.Group>(null);
  const pose=useRef(motion());
  const paused=useGameStore(s=>s.menuOpen);
  useFrame((_,dt)=>{
    if(!body.current||paused)return;
    const actor=body.current;
    const dx=playerPosition.x-actor.position.x,dz=playerPosition.z-actor.position.z;
    const distance=Math.hypot(dx,dz);
    if(distance>12){
      actor.position.set(playerPosition.x-1.6,0,playerPosition.z+1);
      return;
    }
    const step=Math.min(Math.max(0,distance-1.8),Math.min(dt,.1)*6.8);
    if(distance>.01){
      actor.position.x+=dx*step/distance;
      actor.position.z+=dz*step/distance;
      const turn=Math.atan2(dx,dz)-actor.rotation.y;
      actor.rotation.y+=Math.atan2(Math.sin(turn),Math.cos(turn))*(1-Math.exp(-10*dt));
    }
    pose.current.speed=Math.min(1.35,step/Math.max(.001,dt*3.4));
  });
  return <group ref={body} position={[-1.6,0,7]}><Human role="brother" state={pose}/></group>;
}

function Enemy({opening}:{opening:boolean}){
  const ref=useRef<THREE.Group>(null);
  const ai=useRef<"idle"|"pursuit"|"attack"|"stagger"|"death">("idle");
  const cooldown=useRef(0);
  const pose=useRef(motion());
  const store=useGameStore();
  const beat=currentBeat(store.chapter,store.storyStep,store.decisions)!;
  const wound=useCallback((damage:number)=>{
    const state=useGameStore.getState();
    if(state.line>=0||beat.act!=="fight")return;
    pose.current.hit=.38;
    state.setEnemyHealth(state.enemyHealth-damage);
    if(state.enemyHealth<=damage)state.trigger("fight",playerPosition.x,playerPosition.z);
  },[beat.act]);
  useEffect(()=>{
    const attack=(event:Event)=>{
      if(!ref.current||store.menuOpen||store.line>=0||beat.act!=="fight")return;
      const enemies=ref.current;
      const distance=enemies.position.distanceTo(playerPosition);
      const customEvent=event as CustomEvent<{heavy:boolean}>;
      const heavy=customEvent.detail?.heavy===true;
      const staminaCost=heavy?24:15;
      if(distance>=2.3){
        store.setToast("Move closer · "+Math.ceil(distance)+" m away");
        return;
      }
      if(store.stamina>=staminaCost){
        pose.current.hit=.38;
        store.setStamina(store.stamina-staminaCost);
        const now=performance.now();
        if(now>comboWindowUntil){comboStep=1}else{comboStep=Math.min(3,comboStep+1)}
        comboWindowUntil=now+950;
        const comboBonus=comboStep*4;
        const damage=(heavy?38:24+comboBonus)+store.level*3;
        wound(damage);
        if(store.enemyHealth>damage){
          ai.current=heavy?"stagger":"pursuit";
          store.setToast(heavy?"Heavy stagger":"Light combo");
        }
      }
    };
    const arrowHit=(event:Event)=>wound((event as CustomEvent<number>).detail);
    window.addEventListener("game:arrow-hit",arrowHit);
    window.addEventListener("game:attack",attack);
    return()=>{window.removeEventListener("game:attack",attack);window.removeEventListener("game:arrow-hit",arrowHit);};
  },[store,beat.act,wound]);
  useFrame((state,delta)=>{
    if(!ref.current||store.menuOpen||opening)return;
    if(store.line>=0){pose.current.speed=0;pose.current.guard=false;return;}
    delta=Math.min(delta,.08);
    enemyPosition.copy(ref.current.position);
    const t=state.clock.elapsedTime;
    cooldown.current=Math.max(0,cooldown.current-delta);
    const distance=ref.current.position.distanceTo(playerPosition);
    if(store.enemyHealth>50&&store.bossPhase!==1)store.setBossPhase(1);
    if(store.enemyHealth<=50&&store.enemyHealth>25&&store.bossPhase!==2)store.setBossPhase(2);
    if(store.enemyHealth<=25&&store.bossPhase!==3)store.setBossPhase(3);
    if(store.enemyHealth<=0){
      ai.current="death";
    }else if(pose.current.hit>0){
      ai.current="stagger";
    }else if(distance<1.38){
      ref.current.lookAt(playerPosition.x,0,playerPosition.z);
      ai.current="attack";
      if(cooldown.current<=0){
        pose.current.strike=.46;
        pose.current.side*=-1;
        cooldown.current=store.bossPhase===3?1.05:store.bossPhase===2?1.4:1.8;
        if(beat.act==="guard"){
          if(playerCombat.blocking)store.trigger("guard",playerPosition.x,playerPosition.z);
          else store.setToast("Lakshmana: Raise your guard. Hold F.");
          return;
        }
        const perfectDodge=playerCombat.dodgeUntil>performance.now();
        if(!perfectDodge){
          const parryWindow=playerCombat.blocking&&playerCombat.parryUntil>performance.now();
          if(parryWindow){
            wound(18+store.level*2);
            ai.current="stagger";
            store.setToast("Parry — enemy staggered");
          }else{
            const damage=(playerCombat.blocking?3:9)*(store.bossPhase===3?1.35:store.bossPhase===2?1.15:1);
            store.setHealth(store.health-damage);
            if(playerCombat.blocking)store.setToast("Guard — stamina held");
            else store.setToast(store.health<=9?"Near death — restore at checkpoint":"Enemy strike");
          }
        }else{
          store.setToast("Perfect dodge");
        }
      }
    }else if(distance<6.5||(distance<14&&ai.current==="pursuit")){
      ai.current="pursuit";
      const direction=playerPosition.clone().sub(ref.current.position).normalize();
      ref.current.position.add(direction.multiplyScalar(delta*(1.7+(store.bossPhase-1)*.55)));
      ref.current.lookAt(playerPosition.x,ref.current.position.y,playerPosition.z);
    }else{
      ai.current="idle";
      ref.current.position.x+=Math.sin(t*.35)*delta*.12;
    }
    ref.current.position.y=0;
    pose.current.speed=ai.current==="pursuit"?.74:0;
    pose.current.guard=ai.current==="attack"&&pose.current.strike===0;
  });
  return <group ref={ref} position={[beat.x,0,beat.z]} data-player="enemy">
    <Human role={store.chapter===1?"brother":"rival"} state={pose}/>
  </group>;
}

function ForestTerrain(){
  const geometry=useMemo(()=>{
    const g=new THREE.PlaneGeometry(76,76,128,128);
    g.rotateX(-Math.PI/2);
    const positions=g.attributes.position;
    for(let i=0;i<positions.count;i++){
      const x=positions.getX(i);
      const z=positions.getZ(i);
      const elevation=1.1*Math.sin(x*.18)*Math.cos(z*.14)+.48*Math.sin((x+z)*.31)+.12*Math.sin(x*.7-z*.4);
      const forestClear=Math.max(0,1-Math.sqrt(x*x+(z-8)*(z-8))/18);
      const y=elevation*.65*(1-forestClear)*Math.max(0,Math.min(1,(Math.max(Math.abs(x),Math.abs(z))-31)/5))-.012;
      positions.setY(i,y);
    }
    g.computeVertexNormals();
    return g;
  },[]);
  const ground=useSurface("forest_ground_04",17);
  return <mesh receiveShadow geometry={geometry}><meshStandardMaterial {...ground} roughness={.97}/></mesh>;
}


function ForestStream() {
  const texture=useMemo(()=>createStreamTexture(),[]);
  useEffect(()=>()=>texture.dispose(),[texture]);
  const textureRef=useRef(texture);
  const water=useRef<THREE.Mesh>(null);
  useFrame((_,delta)=>{
    textureRef.current.offset.y=(textureRef.current.offset.y+delta*.075)%1;
    if(water.current)water.current.position.y=.12+Math.sin(performance.now()*.0008)*.025;
  });
  return <>
    <mesh ref={water} receiveShadow position={[-18,.12,-10]} rotation={[-Math.PI/2,0,.18]}>
      <planeGeometry args={[5,52,1,48]}/>
      <meshPhysicalMaterial map={texture} color="#b4d2c4" roughness={.2} metalness={.08} transparent opacity={.88} transmission={.12} clearcoat={.85} clearcoatRoughness={.12}/>
    </mesh>
    <mesh position={[-18,1.2,-34]} rotation={[0,0,.18]}>
      <planeGeometry args={[5.2,4,1,24]}/>
      <meshPhysicalMaterial map={texture} color="#d2e8de" roughness={.12} transparent opacity={.72} transmission={.18} emissive="#416c68" emissiveIntensity={.12}/>
    </mesh>
  </>;
}


function createMeadowGeometry(){
    const points:number[]=[],colors:number[]=[];
    let seed=47;
    const random=()=>((seed=seed*16807%2147483647)/2147483647);
    for(let i=0;i<6500;i++){
      const x=random()*46-23,z=random()*44-23;
      const edge=Math.abs(x-1.2*Math.sin(z*.4));
      if(edge<2.1||Math.abs(x+18)<3||random()<.25+.2*Math.sin(x*1.4+z*.8))continue;
      const h=(.1+random()*.38)*Math.min(1,(edge-2)/3);
      const tip=new THREE.Color().setHSL(.16+random()*.1,.45,.3+random()*.2);
      for(let n=0;n<7;n++){
        const a=random()*Math.PI*2,dx=Math.cos(a),dz=Math.sin(a);
        const bx=x+dx*.1,bz=z+dz*.1;
        points.push(bx-dz*.022,-.02,bz+dx*.022,bx+dz*.022,-.02,bz-dx*.022,bx+dx*h*.52,h*(.6+random()*.4),bz+dz*h*.52);
        colors.push(.045,.065,.019,.045,.065,.019,tip.r,tip.g,tip.b);
      }
    }
    const g=new THREE.BufferGeometry();
    g.setAttribute("position",new THREE.Float32BufferAttribute(points,3));
    g.setAttribute("color",new THREE.Float32BufferAttribute(colors,3));
    g.computeVertexNormals();
    return g;
}

function Meadow(){
  const geometry=useMemo(()=>createMeadowGeometry(),[]);
  return <mesh geometry={geometry} receiveShadow><meshStandardMaterial vertexColors side={THREE.DoubleSide}/></mesh>;
}

function Ravine({mountain}:{mountain:boolean}){
  const surface=useSurface("rock_ground",3);
  const ridge=useMemo(()=>{
    const geo=new THREE.PlaneGeometry(80,80,110,110);
    geo.rotateX(-Math.PI/2);
    const a=geo.attributes.position;
    for(let i=0;i<a.count;i++){
      const x=a.getX(i),z=a.getZ(i);
      const edge=THREE.MathUtils.smoothstep(Math.max(Math.abs(x),Math.abs(z)),29,39);
      const folds=Math.abs(Math.sin(x*.23+z*.16)+Math.cos(z*.38)+.3*Math.sin(x*.7-z*.8));
      a.setY(i,-.4+edge*(5+folds*(mountain?8:3)));
    }
    geo.computeVertexNormals();return geo;
  },[mountain]);
  return <group>
    <mesh geometry={ridge} castShadow receiveShadow><meshStandardMaterial {...surface} color={mountain?"#c29571":"#819477"}/></mesh>
    <group position={[mountain?11:-13,0,-9]}>
      {[-1,1].map(sign=><mesh key={sign} castShadow position={[sign*2.9,1.5,0]} scale={[1.6,3.3,2.9]} rotation-z={sign*.24}>
        <dodecahedronGeometry args={[1,1]}/><meshStandardMaterial {...surface} color="#827765"/>
      </mesh>)}
      <mesh position={[0,4.5,-.3]} scale={[4.6,1.65,3.3]} castShadow><dodecahedronGeometry args={[1,1]}/><meshStandardMaterial {...surface} color="#657357"/></mesh>
      <mesh position={[0,1.3,-2.9]} scale={[4,3,1.35]} castShadow><dodecahedronGeometry args={[1,1]}/><meshStandardMaterial {...surface} color="#645649"/></mesh>
    </group>
  </group>
}

function World(){
  const expedition=useGameStore(s=>s.travel.away);
  const chapter=useGameStore(s=>expedition===null?s.chapter:[1,2,5,6,8,9][expedition]);
  const palettes=["#e3c490","#071a12","#593c2f","#101b14","#17150f","#12271d","#211e31","#11324b","#35151b","#433329"];
  const fogColors=["#e3c490","#071a12","#593c2f","#101b14","#17150f","#12271d","#211e31","#11324b","#35151b","#433329"];
  const background=palettes[chapter-1]??palettes[0];
  const night=[5,7,9].includes(chapter);
  const coast=[7,8].includes(chapter);
  const royal=[1,3,10].includes(chapter);
  const fogColor=fogColors[chapter-1]??fogColors[0];
  return <>
    <color attach="background" args={[background]}/>
    <fogExp2 attach="fog" args={[fogColor,.026]}/>
    <Horizon kingdom={royal||chapter===9} evening={royal}/>
    <Environment files="/assets/venice_sunset_hdri.hdr" environmentIntensity={night?.22:.72}/>
    <hemisphereLight intensity={night?.42:.88} color="#daeaff" groundColor="#987355"/>
    <directionalLight name="dharma-sun" castShadow position={[9,13,-23]} shadow-camera-left={-22} shadow-camera-right={22} shadow-camera-top={22} shadow-camera-bottom={-22} shadow-normalBias={.014} shadow-radius={3} intensity={night?1.75:4.4} color={night?"#99caff":"#ffdbad"} shadow-mapSize-width={2048} shadow-mapSize-height={2048}/>
    <directionalLight position={[-4,7,6]} intensity={.62} color="#d9eeff"/>
    {royal?<><RoyalCourt/><Festival/></>:<ForestTerrain/>}
    {!coast&&!royal&&<Meadow/>}
    {!coast&&<Grove garden={royal}/>}
    {coast&&<group><mesh position={[-6,.02,-14]}><boxGeometry args={[9,.14,4.2]}/><meshStandardMaterial color="#997859"/></mesh>
      <mesh rotation-x={-Math.PI/2} position={[0,.06,-13]}>
        <planeGeometry args={[86,48]}/><meshStandardMaterial color="#166677" roughness={.23} metalness={.4}/>
      </mesh>
      {Array.from({length:16},(_,i)=><mesh receiveShadow key={i} position={[Math.sin(i*.64)*1.3,.024,10-i*1.8]}>
        <boxGeometry args={[9,.14,1.76]}/><meshStandardMaterial color={i%2?"#836a4d":"#917859"}/>
      </mesh>)}
    </group>}
    {expedition===null&&<StoryScene/>}
    <Field/>
    {!coast&&!royal&&<ForestStream/>}
    {!royal&&<Shrine/>}
    {chapter===6&&<Courtyard/>}
    {(chapter===2||chapter===6)&&<Ravine mountain={chapter===6}/>}
    {royal&&<group position={[0,0,12]} scale={.73}><Courtyard/></group>}
    {chapter===9&&<group position={[0,0,-39]}><RoyalCourt/></group>}
    {chapter===5&&<group position={[1,0,16]}><Courtyard/></group>}
  </>;
}

export default function Game(){
  useSoundscape();
  const [ready,setReady]=useState(false);
  const [canResume,setCanResume]=useState(false);
  const [hud,setHud]=useState(true);
  const [help,setHelp]=useState(false);
  const store=useGameStore();
  const {health,setToast,setHealth,setStamina}=store;
  const chapter=chapters[store.chapter-1];
  const beat=currentBeat(store.chapter,store.storyStep,store.decisions)!;
  const [accountOpen,setAccountOpen]=useState(false);
  const [introOpen,setIntroOpen]=useState(()=>!new URLSearchParams(window.location.search).has("enter"));
  const [entering,setEntering]=useState(false);
  const [email,setEmail]=useState("");
  const [accountMessage,setAccountMessage]=useState("");
  useEffect(()=>{
    const key=(e:KeyboardEvent)=>{
      if(e.repeat||useGameStore.getState().menuOpen)return;
      // The canvas can still be attaching input handlers on the first rendered frame.
      setIntroOpen(false);
      if(e.code==="KeyH")setHud(value=>!value);
      if(e.code==="KeyT")setHelp(value=>!value);
    };
    window.addEventListener("keydown",key);
    return()=>window.removeEventListener("keydown",key);
  },[]);
  useEffect(()=>{
    if((store.menuOpen||store.line>=0||store.storyFinished)&&document.pointerLockElement)document.exitPointerLock();
  },[store.menuOpen,store.line,store.storyFinished]);
  useEffect(()=>{
    if(!store.toast)return;
    const id=setTimeout(()=>setToast(""),2400);
    return()=>clearTimeout(id);
  },[store.toast,setToast]);
  useEffect(()=>{
    if(health!==0)return;
    setToast("You fell. The last checkpoint restores you.");
    const timer=window.setTimeout(()=>{
      setHealth(100);
      setStamina(100);
      useGameStore.getState().setPosition([0,0,8]);
      setToast("Checkpoint restored");
    },1200);
    return()=>window.clearTimeout(timer);
  },[health,setHealth,setStamina,setToast]);
  const signInAndSync=async()=>{
    const supabase=getCloudClient();
    if(!supabase){setAccountMessage("Add Supabase public keys in Vercel to enable account sync. Your local save is still active.");return;}
    const {error}=await supabase.auth.signInWithOtp({email,options:{emailRedirectTo:window.location.href}});
    if(error){setAccountMessage(error.message);return;}
    setAccountMessage("Check your email for the secure sign-in link, then return here and press Sync current account.");
  };
  const syncCurrentAccount=async()=>{
    const supabase=getCloudClient();
    if(!supabase){setAccountMessage("Cloud saves are not configured yet.");return;}
    const {data:{user}}=await supabase.auth.getUser();
    if(!user){setAccountMessage("Open the sign-in link from your email first.");return;}
    try { await syncProgress(user.id,store); setAccountMessage("Cloud save synchronized."); }
    catch (error) { setAccountMessage(error instanceof Error ? error.message : "Sync failed. Please try again."); }
  };
  return <main className="game-shell moon-play">
    <div className="game-canvas" onClick={()=>{
      if(!matchMedia("(pointer: coarse)").matches&&!document.pointerLockElement&&!store.menuOpen)document.body.requestPointerLock?.()?.catch(()=>{});
    }}><Canvas shadows={store.graphicsPreset!=="Low"} dpr={[1,({Low:1,Medium:1.25,High:1.5,Ultra:2})[store.graphicsPreset]??1.5]} camera={{position:[-2.8,10.6,5],fov:55}} gl={{antialias:true,toneMapping:THREE.ACESFilmicToneMapping,toneMappingExposure:1.04,powerPreference:"high-performance"}}>
        <World/><Player key={String(store.travel.away)+"-"+String(store.trial?.tier)} opening={introOpen} entering={entering} ready={()=>{
          setReady(true);
          try{setCanResume(!!localStorage.getItem("project-dharma-story"));}catch{}
        }} finish={()=>setIntroOpen(false)}/>
        {!free(store)&&!introOpen&&((store.chapter===1&&[4,5].includes(store.storyStep))||(store.chapter>=2&&store.chapter<=6))&&<Lakshmana key={store.chapter}/>}
        {!free(store)&&isDuel(beat)&&!store.storyFinished&&<Enemy key={store.chapter+"-"+store.storyStep} opening={introOpen}/>}
    </Canvas></div>
    {!ready&&<div className="world-wait">Entering {chapter.region}…</div>}
    {ready&&introOpen&&!entering&&<div className="arrival" onClick={()=>{
      setEntering(true);
    }}>
      <p>Chapter {store.chapter} &nbsp; / &nbsp; {chapter.name}</p>
      <h1>{free(store)?lands[landOf(store)]:chapter.region}</h1>
      {!free(store)&&store.chapter===1&&store.storyStep===0&&<p className="prologue">When Rama was born to Kausalya and King Dasharatha, the lamps of Ayodhya burned until dawn. Years passed. Rama and his three brothers studied under Vashishtha. On this morning, Lakshmana came to the training court with news.</p>}
      <button type="button">Enter {free(store)?lands[landOf(store)]:chapter.region} &nbsp; →</button>
      {canResume&&<button type="button" onClick={event=>{
        event.stopPropagation();if(store.resumeStory())setIntroOpen(false);else setCanResume(false);
      }}>Continue story</button>}
      <span>Any key to skip the descent</span>
    </div>}
    {ready&&!introOpen&&hud&&store.line<0&&<FieldUI/>}
    {!free(store)&&ready&&!introOpen&&(hud||store.line>=0||store.storyFinished)&&<StoryPanel/>}
    <div className={`hud ${introOpen||!hud||store.line>=0||store.storyFinished&&!free(store)?"quiet":""} ${help?"show-help":""}`}>
      {(isDuel(beat)||store.health<100||store.stamina<99||help)&&<div className="status-bars">
        <div className="bar-label"><strong>{store.chapter===7?"Hanuman":"Rama"} · LV {store.level}</strong><span>{Math.ceil(store.health)} HP</span></div>
        <div className="bar"><div className="bar-fill health" style={{width:`${store.health}%`}}/></div>
        <div className="bar"><div className="bar-fill stamina" style={{width:`${store.stamina}%`}}/></div>
      </div>}
      <button className="menu-toggle" onClick={store.toggleMenu}>Journey</button>
      <div className="hud-hint">T &nbsp; Controls &nbsp; · &nbsp; H &nbsp; Hide HUD</div>
      {store.chapter!==7&&<div className="equipment">B · {store.weapon} {store.weapon==="Bow"?"  /  Hold X or left mouse · Release to shoot":"  /  Click to strike"}</div>}
      {(store.cameraMode==="first"||store.weapon==="Bow"&&(store.chapter!==7||free(store)))&&<div className="crosshair" id="aim-marker"/>}
      {store.targetLocked&&<div className="lock-label">TARGET LOCKED</div>}
      <div className="controls"><span>WASD Move</span><span>Space Jump</span><span>SHIFT Sprint</span><span>Q Dodge</span><span>F Guard/Parry</span><span>R Heal ({store.healingDraughts})</span><span>L Target</span><span>E Speak</span><span>Click Light</span><span>Right Heavy</span><span>C Camera · Hold V Front</span><span>ESC Menu</span></div>
      {store.toast&&<div className="toast">{store.toast}</div>}
    </div>
    {store.menuOpen&&<div className="overlay-menu"><div className="menu-panel">
      <h2>The Journey</h2><Link className="moon-return" onClick={store.toggleMenu} href="/">Return to title</Link>
      <div className="menu-grid">
        <button disabled={!!store.trial} onClick={store.save}>Save Journey<small>Local checkpoint</small></button>
        <button onClick={store.load}>Restore Save<small>Continue locally</small></button>
        <button onClick={()=>setAccountOpen(true)}>Account & Cloud Save<small>Sign in and sync progress</small></button>
        <button onClick={()=>store.setCameraMode(store.cameraMode==="third"?"first":"third")}>Switch Camera<small>Currently {store.cameraMode}-person</small></button>
        <button onClick={store.toggleTargetLock}>Target Lock<small>{store.targetLocked?"Locked":"Released"} • press L</small></button>
        {(["Low","Medium","High","Ultra"] as const).map(preset=><button key={preset} onClick={()=>store.setGraphicsPreset(preset)}>Graphics: {preset}<small>{store.graphicsPreset===preset?"Active":"Apply preset"}</small></button>)}
        <button onClick={()=>store.setAudioVolume("master",store.masterVolume>=100?60:100)}>Master Audio<small>{store.masterVolume}%</small></button>
        <button onClick={()=>store.setAudioVolume("music",store.musicVolume>=100?0:store.musicVolume===0?30:store.musicVolume<=30?55:100)}>Music<small>{store.musicVolume}%</small></button>
        <button onClick={()=>store.setAudioVolume("sfx",store.sfxVolume>=100?75:100)}>Sound Effects<small>{store.sfxVolume}%</small></button>
        <button disabled={!!store.trial} onClick={()=>store.setWeapon(store.weapon==="Bow"?"Sword":"Bow")}>Switch Weapon<small>Equipped: {store.weapon}</small></button>
        {store.inventory.map(item=><button key={item} onClick={()=>store.discover(item)}>{item}<small>Inventory equipment or consumable</small></button>)}
        {store.skills.map(skill=><button onClick={()=>store.discover(skill)} key={skill}>{skill}<small>Learned skill • {store.level>=2?"Ready":"Requires level 2"}</small></button>)}
        {store.knowledge.map(entry=><div key={entry}>{entry}<small>Discovered lore</small></div>)}
        <button onClick={()=>store.discover("Ramayana traditions vary")}>Read Campaign Chronicle<small>Tradition note</small></button>
        <button onClick={store.resumeStory}>Resume story<small>Last automatic checkpoint</small></button>
        {quests.map(quest=><button disabled key={quest.id}><b>{quest.title}</b><small>{quest.region} • {store.completedQuests.includes(quest.id)?"Completed":quest.id===store.currentQuest?"Active":"Locked"}</small></button>)}
        {encyclopedia.map(entry=><button key={entry.name} onClick={()=>store.discover(entry.name)}><b>{entry.name}</b><small>{entry.category} • {entry.description}</small></button>)}
      </div>
      <button className="close-menu" onClick={store.toggleMenu}>Resume</button>
    </div></div>}
    {accountOpen&&<div className="modal"><div className="modal-card"><p className="eyebrow">Keep your path</p><h2>Account & cloud saves</h2><p>Use a passwordless email link. Progress remains saved locally until cloud sync is configured.</p><input aria-label="Email address" value={email} onChange={e=>setEmail(e.target.value)} placeholder="you@example.com" type="email"/><button className="sync-button" onClick={signInAndSync}>Send sign-in link</button><button className="text-button" onClick={syncCurrentAccount}>Sync current account</button>{accountMessage&&<p className="account-message">{accountMessage}</p>}<button className="text-button" onClick={()=>setAccountOpen(false)}>Close</button></div></div>}
  </main>;
}
