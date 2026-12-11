"use client";

import { Canvas, useFrame, useThree } from "@react-three/fiber";
import { Environment, Float, Stars, useAnimations, useGLTF } from "@react-three/drei";
import { CuboidCollider, Physics, RigidBody } from "@react-three/rapier";
import { useEffect, useMemo, useRef, useState } from "react";
import * as THREE from "three";
import { clone as cloneSkeleton } from "three/examples/jsm/utils/SkeletonUtils.js";
import { chapters, encyclopedia } from "@/content/chapters";
import { quests } from "@/content/quests";
import { useGameStore } from "@/game/store";
import { getCloudClient, syncProgress } from "@/lib/cloud-save";

const playerPosition = new THREE.Vector3(0, 0, 8);
const enemyPosition = new THREE.Vector3(0, 0, -5);
const playerCombat={blocking:false,dodgeUntil:0,parryUntil:0,verticalVelocity:0};
let comboWindowUntil=0;
let comboStep=0;

function createForestFloorTexture() {
  const canvas = document.createElement("canvas");
  canvas.width = 512;
  canvas.height = 512;
  const context = canvas.getContext("2d");
  if (!context) throw new Error("Could not create the forest ground texture.");
  context.fillStyle = "#65714f";
  context.fillRect(0, 0, canvas.width, canvas.height);
  for (let i = 0; i < 2800; i += 1) {
    const seed = i * 127.1;
    const x = (Math.sin(seed) * 0.5 + 0.5) * canvas.width;
    const y = (Math.sin(seed * 0.73) * 0.5 + 0.5) * canvas.height;
    const radius = 0.35 + (Math.sin(seed * 2.17) * 0.5 + 0.5) * 1.8;
    const shade = Math.round(48 + (Math.sin(seed * 1.31) * 0.5 + 0.5) * 42);
    context.fillStyle = `rgba(${shade},${shade + 13},${shade - 4},0.12)`;
    context.beginPath();
    context.ellipse(x, y, radius * 1.7, radius, seed, 0, Math.PI * 2);
    context.fill();
  }
  const texture = new THREE.CanvasTexture(canvas);
  texture.wrapS = THREE.RepeatWrapping;
  texture.wrapT = THREE.RepeatWrapping;
  texture.repeat.set(12, 12);
  texture.colorSpace = THREE.SRGBColorSpace;
  texture.anisotropy = 8;
  return texture;
}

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

function Player() {
  const ref=useRef<THREE.Group>(null);
  const keys=useRef<Record<string,boolean>>({});
  const yaw=useRef(0);
  const positionSaveUntil=useRef(0);
  const model=useGLTF("/assets/characters/Enemy.glb");
  const modelScene=useMemo(()=>cloneSkeleton(model.scene),[model.scene]);
  const animations=useAnimations(model.animations,ref);
  const activeAction=useRef<THREE.AnimationAction|null>(null);
  const { camera }=useThree();
  const store=useGameStore();
  useEffect(()=>{
    if(!ref.current)return;
    ref.current.position.set(...store.position);
    playerPosition.set(...store.position);
  },[store.position]);
  useEffect(()=>{
    const down=(e:KeyboardEvent)=>{
      keys.current[e.code]=true;
      if(e.code==="KeyC"){store.setCameraMode(store.cameraMode==="third"?"first":"third")}
      if(e.code==="Escape")store.toggleMenu();
      if(e.code==="KeyF")playerCombat.blocking=true;
      if(e.code==="KeyF")playerCombat.parryUntil=performance.now()+240;
      if(e.code==="KeyL")store.toggleTargetLock();
      if(e.code==="KeyE"){
        if(playerPosition.distanceTo(new THREE.Vector3(6,0,-8))<4){
          store.setToast("Character dialogue is not yet integrated.");
        }
      }
      if(e.code==="KeyQ"&&store.stamina>=20){store.setStamina(store.stamina-20);playerCombat.dodgeUntil=performance.now()+600}
      if(e.code==="Space"&&playerCombat.verticalVelocity===0&&store.stamina>=12){store.setStamina(store.stamina-12);playerCombat.verticalVelocity=6}
      if(e.code==="KeyR")store.useHealingDraught();
    };
    const up=(e:KeyboardEvent)=>{keys.current[e.code]=false;if(e.code==="KeyF")playerCombat.blocking=false};
    const move=(e:MouseEvent)=>{if(document.pointerLockElement)yaw.current-=e.movementX*.002};
    const attack=(e:MouseEvent)=>{
      if(store.menuOpen)return;
      if(e.button===0)window.dispatchEvent(new CustomEvent("game:attack",{detail:{heavy:false}}));
      if(e.button===2)window.dispatchEvent(new CustomEvent("game:attack",{detail:{heavy:true}}));
    };
    const context=(e:MouseEvent)=>e.preventDefault();
    window.addEventListener("keydown",down);window.addEventListener("keyup",up);window.addEventListener("mousemove",move);window.addEventListener("mousedown",attack);
    window.addEventListener("contextmenu",context);
    return()=>{window.removeEventListener("keydown",down);window.removeEventListener("keyup",up);window.removeEventListener("mousemove",move);window.removeEventListener("mousedown",attack);window.removeEventListener("contextmenu",context)};
  },[store]);
  useFrame((_,delta)=>{
    if(!ref.current||store.menuOpen)return;
    const forward=(keys.current.KeyW?1:0)-(keys.current.KeyS?1:0);
    const side=(keys.current.KeyD?1:0)-(keys.current.KeyA?1:0);
    const running=keys.current.ShiftLeft&&forward>0&&store.stamina>0;
    const dodging=playerCombat.dodgeUntil>performance.now();
    const speed=(dodging?12:running?8:4)*delta;
    const dx=(-Math.sin(yaw.current)*forward+Math.cos(yaw.current)*side)*speed;
    const dz=(-Math.cos(yaw.current)*forward-Math.sin(yaw.current)*side)*speed;
    ref.current.position.x=THREE.MathUtils.clamp(ref.current.position.x+dx,-30,30);
    ref.current.position.z=THREE.MathUtils.clamp(ref.current.position.z+dz,-30,30);
    playerCombat.verticalVelocity-=18*delta;
    ref.current.position.y=Math.max(0,ref.current.position.y+playerCombat.verticalVelocity*delta);
    if(ref.current.position.y===0&&playerCombat.verticalVelocity<0)playerCombat.verticalVelocity=0;
    ref.current.rotation.y=yaw.current+Math.PI;
    playerPosition.copy(ref.current.position);
    const now=performance.now();
    if(now>=positionSaveUntil.current){
      positionSaveUntil.current=now+500;
      const p=ref.current.position;
      store.setPosition([p.x,p.y,p.z]);
    }
    if(running)store.setStamina(store.stamina-24*delta);else store.setStamina(store.stamina+12*delta);
    const position=ref.current.position;
    if(store.cameraMode==="third"){
      if(store.targetLocked){
        const offset=new THREE.Vector3().subVectors(position,enemyPosition).normalize().multiplyScalar(8);
        camera.position.lerp(new THREE.Vector3(position.x+offset.x+1.2,position.y+3.8,position.z+offset.z),.1);
        camera.lookAt(enemyPosition.x,enemyPosition.y+1.3,enemyPosition.z);
      }else{
        const distance=8.2;
        const shoulder=1.2;
        camera.position.lerp(new THREE.Vector3(
          position.x+distance*Math.sin(yaw.current)+shoulder*Math.cos(yaw.current),
          position.y+3.8,
          position.z+distance*Math.cos(yaw.current)-shoulder*Math.sin(yaw.current),
        ),.1);
        camera.lookAt(position.x,position.y+1.25,position.z);
      }
    }else{
      camera.position.lerp(new THREE.Vector3(position.x,position.y+2,position.z),.25);
      camera.lookAt(position.x-Math.sin(yaw.current)*10,position.y+1.5,position.z-Math.cos(yaw.current)*10);
    }
    const clipName=running?"Run":forward||side?"Walk":"Idle";
    const next=animations.actions[clipName]??Object.values(animations.actions).find(Boolean)??null;
    if(next&&next!==activeAction.current){
      activeAction.current?.fadeOut(.18);
      next.reset().fadeIn(.18).play();
      activeAction.current=next;
    }
  });
  return <group ref={ref} position={[0,0,8]} visible={store.cameraMode==="third"}>
    <primitive object={modelScene} scale={.7} position={[0,-.05,0]} />
  </group>;
}

function Enemy(){
  const ref=useRef<THREE.Group>(null);
  const ai=useRef<"idle"|"pursuit"|"attack"|"stagger"|"death">("idle");
  const cooldown=useRef(0);
  const model=useGLTF("/assets/characters/Enemy.glb");
  const modelScene=useMemo(()=>cloneSkeleton(model.scene),[model.scene]);
  const animations=useAnimations(model.animations,ref);
  const activeAction=useRef<THREE.AnimationAction|null>(null);
  const store=useGameStore();
  useEffect(()=>{
    const attack=(event:Event)=>{
      if(!ref.current||store.menuOpen)return;
      const enemies=ref.current;
      const distance=enemies.position.distanceTo(playerPosition);
      const customEvent=event as CustomEvent<{heavy:boolean}>;
      const heavy=customEvent.detail?.heavy===true;
      const staminaCost=heavy?24:15;
      if(distance<4&&store.stamina>=staminaCost){
        store.setStamina(store.stamina-staminaCost);
        const now=performance.now();
        if(now>comboWindowUntil){comboStep=1}else{comboStep=Math.min(3,comboStep+1)}
        comboWindowUntil=now+950;
        const comboBonus=comboStep*4;
        const damage=(heavy?38:24+comboBonus)+store.level*3;
        store.setEnemyHealth(store.enemyHealth-damage);
        if(store.enemyHealth-damage<=0){
          store.defeatEnemy();store.addXp(120);store.completeQuest(quests[store.chapter-1]?.id??"rama-birth");store.nextChapter();
          enemies.position.set(8+Math.random()*8,0,-5-Math.random()*10);
        }else{
          ai.current=heavy?"stagger":"pursuit";
          store.setToast(heavy?"Heavy stagger":"Light combo");
        }
      }
    };
    window.addEventListener("game:attack",attack);
    return()=>window.removeEventListener("game:attack",attack);
  },[store]);
  useFrame((state,delta)=>{
    if(!ref.current)return;
    enemyPosition.copy(ref.current.position);
    const t=state.clock.elapsedTime;
    cooldown.current=Math.max(0,cooldown.current-delta);
    const distance=ref.current.position.distanceTo(playerPosition);
    if(store.enemyHealth>50&&store.bossPhase!==1)store.setBossPhase(1);
    if(store.enemyHealth<=50&&store.enemyHealth>25&&store.bossPhase!==2)store.setBossPhase(2);
    if(store.enemyHealth<=25&&store.bossPhase!==3)store.setBossPhase(3);
    if(store.enemyHealth<=0){
      ai.current="death";
    }else if(distance<3.2){
      ai.current="attack";
      if(cooldown.current<=0){
        cooldown.current=store.bossPhase===3?1.05:store.bossPhase===2?1.4:1.8;
        const perfectDodge=playerCombat.dodgeUntil>performance.now();
        if(!perfectDodge){
          const parryWindow=playerCombat.blocking&&playerCombat.parryUntil>performance.now();
          if(parryWindow){
            store.setEnemyHealth(store.enemyHealth-(18+store.level*2));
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
    }else if(distance<14){
      ai.current="pursuit";
      const direction=playerPosition.clone().sub(ref.current.position).normalize();
      ref.current.position.add(direction.multiplyScalar(delta*(1.7+(store.bossPhase-1)*.55)));
      ref.current.lookAt(playerPosition.x,ref.current.position.y,playerPosition.z);
    }else{
      ai.current="idle";
      ref.current.position.x+=Math.sin(t*.35)*delta*.12;
    }
    ref.current.position.y=Math.sin(t*2)*.08;
    if(ai.current==="death")ref.current.rotation.z+=delta*.8;
    const enemyClip=ai.current==="pursuit"?"Walking":ai.current==="attack"?"Punch":"Idle";
    const nextEnemy=animations.actions[enemyClip]??Object.values(animations.actions).find(Boolean)??null;
    if(nextEnemy&&nextEnemy!==activeAction.current){
      activeAction.current?.fadeOut(.18);
      nextEnemy.reset().fadeIn(.18).play();
      activeAction.current=nextEnemy;
    }
  });
  return <group ref={ref} position={[0,0,-5]} data-player="enemy">
    <primitive object={modelScene} scale={.7} position={[0,-.08,0]} />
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
      const y=elevation*.65*forestClear;
      positions.setY(i,y);
    }
    g.computeVertexNormals();
    return g;
  },[]);
  const groundTexture=useMemo(()=>createForestFloorTexture(),[]);
  return <RigidBody type="fixed" colliders={false}>
    <CuboidCollider args={[38,.1,38]} position={[0,-.12,0]}/>
    <mesh receiveShadow geometry={geometry}><meshStandardMaterial map={groundTexture} roughness={.96} metalness={.02}/></mesh>
  </RigidBody>;
}

function AncientTree({position,scale=1}: {position:[number,number,number];scale?:number}){
  const canopy=useRef<THREE.Group>(null);
  useFrame((state)=>{
    if(canopy.current)canopy.current.rotation.z=Math.sin(state.clock.elapsedTime*.28+position[0])*.012;
  });
  return <group position={position} scale={scale}>
    <mesh castShadow receiveShadow position={[0,4.2,0]}><cylinderGeometry args={[.24,.62,8.4,24,8]}/><meshStandardMaterial color="#493526" roughness={.94} metalness={.01}/></mesh>
    {[-1,1].map((side)=> <mesh key={side} castShadow position={[side*.95,4.6,-.05]} rotation={[0,0,-side*.62]}><cylinderGeometry args={[.12,.24,3.8,16,5]}/><meshStandardMaterial color="#503a2a" roughness={.96}/></mesh>)}
    {[-2.2,-1.1,1.1,2.2].map((side)=> <mesh key={side} castShadow position={[side*.38,.48,.1]} rotation={[0,0,-side*.31]}><coneGeometry args={[.28,2.6,16]}/><meshStandardMaterial color="#493526" roughness={.98}/></mesh>)}
    <group ref={canopy}>
      {[
        [-1.25,6.9,.05,1.6],[-.3,7.8,.4,1.75],[.85,7.05,-.2,1.65],
        [.1,8.7,.1,1.5],[-2,7.8,-.4,1.2],[1.9,7.9,.3,1.25],
      ].map(([x,y,z,r],i)=><mesh key={i} castShadow position={[x,y,z]} scale={[r*1.15,r*.84,r]}><sphereGeometry args={[1,24,18]}/><meshStandardMaterial color={i%3===0?"#355c3e":i%2?"#284b34":"#426747"} roughness={.91} metalness={.01}/></mesh>)}
    </group>
  </group>;
}

function ForestStream() {
  const texture=useMemo(()=>createStreamTexture(),[]);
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

function Sage(){
  const sage=useGLTF("/assets/characters/Enemy.glb");
  const scene=useMemo(()=>cloneSkeleton(sage.scene),[sage.scene]);
  return <group position={[6,0,-8]}>
    <primitive object={scene} scale={.7} position={[0,0,0]} />
    <pointLight position={[0,2.8,0]} intensity={1.4} distance={6} color="#ffc66d"/>
    <mesh position={[0,3.35,0]}><sphereGeometry args={[.09,12,8]}/><meshBasicMaterial color="#ffd98a"/></mesh>
  </group>;
}

function World(){
  const chapter=useGameStore((state)=>state.chapter);
  const palettes=["#473322","#071a12","#593c2f","#101b14","#17150f","#12271d","#211e31","#11324b","#35151b","#433329"];
  const fogColors=["#473322","#071a12","#593c2f","#101b14","#17150f","#12271d","#211e31","#11324b","#35151b","#433329"];
  const background=palettes[chapter-1]??palettes[0];
  const fogColor=fogColors[chapter-1]??fogColors[0];
  return <>
    <color attach="background" args={[background]}/>
    <fog attach="fog" args={[fogColor,18,55]}/>
    <hemisphereLight intensity={1.35} color="#e7c98f" groundColor="#183126"/>
    <directionalLight castShadow position={[12,18,8]} intensity={3.1} color="#ffd59a" shadow-mapSize-width={2048} shadow-mapSize-height={2048}/>
    <ForestTerrain/>
    {Array.from({length:36}).map((_,i)=>{
      const a=i*2.399;const r=16+(i%6)*3.2;
      return <AncientTree key={i} position={[Math.cos(a)*r,0,Math.sin(a)*r]} scale={.82+(i%4)*.13}/>
    })}
    <Sage/>
    <ForestStream/>
    {[-24,-18,-12,18,24].map((x,i)=><mesh key={x} castShadow position={[x,-1,-24-i*2]} rotation={[0,i*.18,0]}><coneGeometry args={[5+i%2,12,7]}/><meshStandardMaterial color="#31483c" roughness={1}/></mesh>)}
    <group position={[-7,0,-14]}>
      {[-2,2].map(x=><mesh key={x} castShadow position={[x,2.4,0]}><boxGeometry args={[.7,4.8,1.1]}/><meshStandardMaterial color="#77705a" roughness={.78}/></mesh>)}
      <mesh castShadow position={[0,5.2,0]}><boxGeometry args={[5.8,.55,1.3]}/><meshStandardMaterial color="#888064" roughness={.72}/></mesh>
      {[-1.8,-.9,0,.9,1.8].map(x=><mesh key={x} castShadow position={[x,5.55,.02]}><torusGeometry args={[.28,.07,6,12,Math.PI]}/><meshStandardMaterial color="#9a9275" roughness={.65}/></mesh>)}
    </group>
    <Float speed={1.5} floatIntensity={.8}><mesh position={[-7,4.8,-12]}><octahedronGeometry args={[.45,1]}/><meshStandardMaterial color="#f2c66a" emissive="#9a5a25" emissiveIntensity={1.8}/></mesh></Float>
    <Stars radius={45} depth={25} count={500} factor={2} fade/>
  </>;
}

export default function Game(){
  const store=useGameStore();
  const {health,setToast,setHealth,setStamina}=store;
  const chapter=chapters[store.chapter-1];
  const [accountOpen,setAccountOpen]=useState(false);
  const [introOpen,setIntroOpen]=useState(true);
  const [email,setEmail]=useState("");
  const [accountMessage,setAccountMessage]=useState("");
  useEffect(()=>{
    const el=document.body;const enter=()=>{if(el.requestPointerLock)el.requestPointerLock()};
    window.addEventListener("click",enter,{once:true});
    return()=>window.removeEventListener("click",enter);
  },[]);
  useEffect(()=>{
    const timer=window.setTimeout(()=>setIntroOpen(false),5200);
    return()=>window.clearTimeout(timer);
  },[]);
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
      playerPosition.set(0,0,8);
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
  return <main className="game-shell">
    <div className="game-canvas"><Canvas shadows dpr={[1,1.5]} camera={{position:[6,5,10],fov:55}} gl={{antialias:true,toneMapping:THREE.ACESFilmicToneMapping,toneMappingExposure:1.12,powerPreference:"high-performance"}}><Physics gravity={[0,-18,0]}><World/><Player/><Enemy/><Environment preset="forest"/></Physics></Canvas></div>
    {introOpen&&<div className="cinematic-intro" onClick={()=>setIntroOpen(false)}>
      <p>CHAPTER I</p>
      <h1>{chapter.name.toUpperCase()}</h1>
      <span>{chapter.chapterLine}</span>
    </div>}
    <div className="hud">
      <div className="status-bars">
        <div className="bar-label"><strong>Prototype Hero</strong><span>LV {store.level}</span></div>
        <div className="bar"><div className="bar-fill health" style={{width:`${store.health}%`}}/></div>
        <div className="bar"><div className="bar-fill stamina" style={{width:`${store.stamina}%`}}/></div>
      </div>
      <button className="menu-toggle" onClick={store.toggleMenu}>Journey</button>
      <div className="quest-card"><small>Chapter {store.chapter} • Main objective</small><h3>{chapter.name}</h3><p>{chapter.objective}</p></div>
      {store.cameraMode==="first"&&<div className="crosshair"/>}
      {chapter.encounter&&<div className="boss-bar"><strong>{chapter.encounter} • Phase {store.bossPhase}</strong><div className="bar"><div className="bar-fill health" style={{width:`${store.enemyHealth}%`}}/></div></div>}
      {store.targetLocked&&<div className="lock-label">TARGET LOCKED</div>}
      <div className="controls"><span>WASD Move</span><span>SHIFT Sprint</span><span>Q Dodge</span><span>F Guard/Parry</span><span>R Heal ({store.healingDraughts})</span><span>L Target</span><span>E Speak</span><span>Click Light</span><span>Right Heavy</span><span>C Camera</span><span>ESC Menu</span></div>
      {store.toast&&<div className="toast">{store.toast}</div>}
    </div>
    {store.menuOpen&&<div className="overlay-menu"><div className="menu-panel">
      <h2>The Journey</h2>
      <div className="menu-grid">
        <button onClick={store.save}>Save Journey<small>Local checkpoint</small></button>
        <button onClick={store.load}>Restore Save<small>Continue locally</small></button>
        <button onClick={()=>setAccountOpen(true)}>Account & Cloud Save<small>Sign in and sync progress</small></button>
        <button onClick={()=>store.setCameraMode(store.cameraMode==="third"?"first":"third")}>Switch Camera<small>Currently {store.cameraMode}-person</small></button>
        <button onClick={store.toggleTargetLock}>Target Lock<small>{store.targetLocked?"Locked":"Released"} • press L</small></button>
        {(["Low","Medium","High","Ultra"] as const).map(preset=><button key={preset} onClick={()=>store.setGraphicsPreset(preset)}>Graphics: {preset}<small>{store.graphicsPreset===preset?"Active":"Apply preset"}</small></button>)}
        <button onClick={()=>store.setAudioVolume("master",store.masterVolume>=100?60:100)}>Master Audio<small>{store.masterVolume}%</small></button>
        <button onClick={()=>store.setAudioVolume("music",store.musicVolume>=100?55:100)}>Music<small>{store.musicVolume}%</small></button>
        <button onClick={()=>store.setAudioVolume("sfx",store.sfxVolume>=100?75:100)}>Sound Effects<small>{store.sfxVolume}%</small></button>
        <button onClick={()=>store.setWeapon(store.weapon==="Bow"?"Sword":"Bow")}>Switch Weapon<small>Equipped: {store.weapon}</small></button>
        {store.inventory.map(item=><button key={item} onClick={()=>store.discover(item)}>{item}<small>Inventory equipment or consumable</small></button>)}
        {store.skills.map(skill=><button key={skill}>{skill}<small>Learned skill • {store.level>=2?"Ready":"Requires level 2"}</small></button>)}
        {store.knowledge.map(entry=><button key={entry}>{entry}<small>Discovered lore</small></button>)}
        <button onClick={()=>store.discover("Ramayana traditions vary")}>Read Campaign Chronicle<small>Tradition note</small></button>
        <button onClick={()=>store.nextChapter()}>Advance Chapter<small>Only after completing the region objective</small></button>
        {quests.map(quest=><button key={quest.id} onClick={()=>store.completeQuest(quest.id)}><b>{quest.title}</b><small>{quest.region} • {store.completedQuests.includes(quest.id)?"Completed":quest.type}</small></button>)}
        {encyclopedia.map(entry=><button key={entry.name}><b>{entry.name}</b><small>{entry.category} • {entry.description}</small></button>)}
      </div>
      <button className="close-menu" onClick={store.toggleMenu}>Resume</button>
    </div></div>}
    {accountOpen&&<div className="modal"><div className="modal-card"><p className="eyebrow">Keep your path</p><h2>Account & cloud saves</h2><p>Use a passwordless email link. Progress remains saved locally until cloud sync is configured.</p><input aria-label="Email address" value={email} onChange={e=>setEmail(e.target.value)} placeholder="you@example.com" type="email"/><button className="sync-button" onClick={signInAndSync}>Send sign-in link</button><button className="text-button" onClick={syncCurrentAccount}>Sync current account</button>{accountMessage&&<p className="account-message">{accountMessage}</p>}<button className="text-button" onClick={()=>setAccountOpen(false)}>Close</button></div></div>}
  </main>;
}
