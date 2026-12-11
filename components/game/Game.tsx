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
          store.makeDecision("Spoke with Sage Varada");
          store.discover("Varada's Forest Warning");
          store.setToast("Sage Varada: “The amber road remembers every choice.”");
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
    ref.current.rotation.y=yaw.current;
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
        const offset=new THREE.Vector3().subVectors(position,enemyPosition).normalize().multiplyScalar(7);
        camera.position.lerp(new THREE.Vector3(position.x+offset.x,position.y+5,position.z+offset.z),.12);
        camera.lookAt(enemyPosition.x,enemyPosition.y+1.4,enemyPosition.z);
      }else{
        camera.position.lerp(new THREE.Vector3(position.x+7*Math.sin(yaw.current),position.y+5,position.z+7*Math.cos(yaw.current)),.08);
        camera.lookAt(position.x,position.y+1.4,position.z);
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
    <primitive object={modelScene} scale={1.55} position={[0,-.05,0]} />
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
          store.defeatEnemy();store.addXp(120);store.completeQuest(quests[store.chapter-1]?.id??"awakening-1");store.nextChapter();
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
    <primitive object={modelScene} scale={1} position={[0,-.08,0]} />
  </group>;
}

function ForestTerrain(){
  const geometry=useMemo(()=>{
    const g=new THREE.PlaneGeometry(76,76,64,64);
    g.rotateX(-Math.PI/2);
    const positions=g.attributes.position;
    const colors:number[]=[];
    for(let i=0;i<positions.count;i++){
      const x=positions.getX(i);
      const z=positions.getZ(i);
      const elevation=1.1*Math.sin(x*.18)*Math.cos(z*.14)+.48*Math.sin((x+z)*.31)+.12*Math.sin(x*.7-z*.4);
      const forestClear=Math.max(0,1-Math.sqrt(x*x+(z-8)*(z-8))/18);
      const y=elevation*.65*forestClear;
      positions.setY(i,y);
      const shade=new THREE.Color().lerpColors(new THREE.Color("#4a6441"),new THREE.Color("#1e3f32"),Math.max(0,Math.min(1,(y+1)/3)));
      colors.push(shade.r,shade.g,shade.b);
    }
    g.setAttribute("color",new THREE.Float32BufferAttribute(colors,3));
    g.computeVertexNormals();
    return g;
  },[]);
  return <RigidBody type="fixed" colliders={false}>
    <CuboidCollider args={[38,.1,38]} position={[0,-.12,0]}/>
    <mesh receiveShadow geometry={geometry}><meshStandardMaterial vertexColors roughness={.86} metalness={.04}/></mesh>
  </RigidBody>;
}

function AncientTree({position,scale=1}: {position:[number,number,number];scale?:number}){
  const crown=useMemo(()=>[
    new THREE.Vector3(-.8,5.4,.2),
    new THREE.Vector3(.1,6.2,.7),
    new THREE.Vector3(.9,5.3,-.2),
    new THREE.Vector3(.15,7,.1),
  ],[]);
  return <group position={position} scale={scale}>
    <mesh castShadow position={[0,2.7,0]}><cylinderGeometry args={[.28,.55,5.4,10]}/><meshStandardMaterial color="#4b3322" roughness={1}/></mesh>
    {crown.map((p,i)=><mesh key={i} castShadow position={p} scale={[1.5,1.15,1.35]}><icosahedronGeometry args={[1.25,2]}/><meshStandardMaterial color={i%2?"#1f4c38":"#315e43"} roughness={.92}/></mesh>)}
  </group>;
}

function Sage(){
  const sage=useGLTF("/assets/characters/Enemy.glb");
  const scene=useMemo(()=>cloneSkeleton(sage.scene),[sage.scene]);
  return <group position={[6,0,-8]}>
    <primitive object={scene} scale={1.45} position={[0,0,0]} />
    <pointLight position={[0,2.8,0]} intensity={1.4} distance={6} color="#ffc66d"/>
    <mesh position={[0,3.35,0]}><sphereGeometry args={[.09,12,8]}/><meshBasicMaterial color="#ffd98a"/></mesh>
  </group>;
}

function World(){
  const chapter=useGameStore((state)=>state.chapter);
  const palettes=["#071513","#1d1710","#151b32","#28121b","#241b12"];
  const fogColors=["#071513","#20170f","#151b32","#28121b","#241b12"];
  const background=palettes[chapter-1]??palettes[0];
  const fogColor=fogColors[chapter-1]??fogColors[0];
  return <>
    <color attach="background" args={[background]}/>
    <fog attach="fog" args={[fogColor,18,55]}/>
    <hemisphereLight intensity={1.35} color="#e7c98f" groundColor="#183126"/>
    <directionalLight castShadow position={[12,18,8]} intensity={3.1} color="#ffd59a" shadow-mapSize-width={2048} shadow-mapSize-height={2048}/>
    <ForestTerrain/>
    {Array.from({length:24}).map((_,i)=>{
      const a=i*2.399;const r=7+(i%6)*3.4;
      return <AncientTree key={i} position={[Math.cos(a)*r,0,Math.sin(a)*r]} scale={.75+(i%4)*.12}/>
    })}
    <Sage/>
    <mesh receiveShadow position={[-18,.12,-10]} rotation={[-Math.PI/2,0,.18]}><planeGeometry args={[5,52,12,12]}/><meshPhysicalMaterial color="#497f82" roughness={.18} metalness={.08} transparent opacity={.78} transmission={.12}/></mesh>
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
  const [challengeOpen,setChallengeOpen]=useState(false);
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
    setToast("You fell. The hermitage lantern restores you.");
    const timer=window.setTimeout(()=>{
      setHealth(100);
      setStamina(100);
      playerPosition.set(0,0,8);
      setToast("Checkpoint restored");
    },1200);
    return()=>window.clearTimeout(timer);
  },[health,setHealth,setStamina,setToast]);
  const answerChallenge=(index:number)=>{
    if(index===chapter.challenge.correct){store.addXp(75);store.discover(chapter.name);store.setToast(`Correct — ${chapter.challenge.lesson}`)}
    else store.setToast(`Reflect and try again — ${chapter.challenge.lesson}`);
    setChallengeOpen(false);
  };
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
      <h1>THE FORGOTTEN FOREST</h1>
      <span>Where the old paths remember</span>
    </div>}
    <div className="hud">
      <div className="status-bars">
        <div className="bar-label"><strong>Arjun</strong><span>LV {store.level}</span></div>
        <div className="bar"><div className="bar-fill health" style={{width:`${store.health}%`}}/></div>
        <div className="bar"><div className="bar-fill stamina" style={{width:`${store.stamina}%`}}/></div>
      </div>
      <button className="menu-toggle" onClick={store.toggleMenu}>Journey</button>
      <div className="quest-card"><small>Chapter {store.chapter} • Main objective</small><h3>{chapter.name}</h3><p>{chapter.objective}</p></div>
      {store.cameraMode==="first"&&<div className="crosshair"/>}
      <div className="boss-bar"><strong>{chapter.enemy} • Phase {store.bossPhase}</strong><div className="bar"><div className="bar-fill health" style={{width:`${store.enemyHealth}%`}}/></div></div>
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
        <button onClick={()=>setChallengeOpen(true)}>Learning Challenge<small>Earn 75 XP • {chapter.region}</small></button>
        <button onClick={()=>store.setCameraMode(store.cameraMode==="third"?"first":"third")}>Switch Camera<small>Currently {store.cameraMode}-person</small></button>
        <button onClick={store.toggleTargetLock}>Target Lock<small>{store.targetLocked?"Locked":"Released"} • press L</small></button>
        {(["Low","Medium","High","Ultra"] as const).map(preset=><button key={preset} onClick={()=>store.setGraphicsPreset(preset)}>Graphics: {preset}<small>{store.graphicsPreset===preset?"Active":"Apply preset"}</small></button>)}
        <button onClick={()=>store.setAudioVolume("master",store.masterVolume>=100?60:100)}>Master Audio<small>{store.masterVolume}%</small></button>
        <button onClick={()=>store.setAudioVolume("music",store.musicVolume>=100?55:100)}>Music<small>{store.musicVolume}%</small></button>
        <button onClick={()=>store.setAudioVolume("sfx",store.sfxVolume>=100?75:100)}>Sound Effects<small>{store.sfxVolume}%</small></button>
        <button onClick={()=>store.makeDecision("Protected the shrine")}>Protect the Shrine<small>Narrative choice</small></button>
        <button onClick={()=>store.makeDecision("Sought the hidden witness")}>Seek Hidden Truth<small>Narrative choice</small></button>
        <button onClick={()=>store.setWeapon(store.weapon==="Sunsteel"?"Ash Bow":"Sunsteel")}>Switch Weapon<small>Equipped: {store.weapon}</small></button>
        {store.inventory.map(item=><button key={item} onClick={()=>store.discover(item)}>{item}<small>Inventory equipment or consumable</small></button>)}
        {store.skills.map(skill=><button key={skill}>{skill}<small>Learned skill • {store.level>=2?"Ready":"Requires level 2"}</small></button>)}
        {store.knowledge.map(entry=><button key={entry}>{entry}<small>Discovered lore</small></button>)}
        <button onClick={()=>store.discover("The Dharma of Shelter")}>Read Nearby Tablet<small>Discover mythology knowledge</small></button>
        <button onClick={()=>{store.makeDecision("Varada joined the crossing");}}>Speak with Varada<small>Trust {store.relationships.Varada}</small></button>
        <button onClick={()=>store.nextChapter()}>Advance Chapter<small>Only after completing the region objective</small></button>
        {quests.map(quest=><button key={quest.id} onClick={()=>store.completeQuest(quest.id)}><b>{quest.title}</b><small>{quest.region} • {store.completedQuests.includes(quest.id)?"Completed":quest.type}</small></button>)}
        {store.chapter===5&&<>
          <button onClick={()=>store.chooseEnding("Guardian")}>Choose the Guardian Ending<small>Preserve the realm through mercy</small></button>
          <button onClick={()=>store.chooseEnding("Seeker")}>Choose the Seeker Ending<small>Reveal the hidden witness</small></button>
        </>}
        {encyclopedia.map(entry=><button key={entry.name}><b>{entry.name}</b><small>{entry.category} • {entry.description}</small></button>)}
      </div>
      <button className="close-menu" onClick={store.toggleMenu}>Resume</button>
    </div></div>}
    {challengeOpen&&<div className="modal"><div className="modal-card"><p className="eyebrow">Mythology field notes</p><h2>{chapter.name}</h2><p>{chapter.challenge.question}</p><div className="answer-list">{chapter.challenge.answers.map((answer:string,index:number)=><button key={answer} onClick={()=>answerChallenge(index)}>{answer}</button>)}</div><button className="text-button" onClick={()=>setChallengeOpen(false)}>Return to journey</button></div></div>}
    {accountOpen&&<div className="modal"><div className="modal-card"><p className="eyebrow">Keep your path</p><h2>Account & cloud saves</h2><p>Use a passwordless email link. Progress remains saved locally until cloud sync is configured.</p><input aria-label="Email address" value={email} onChange={e=>setEmail(e.target.value)} placeholder="you@example.com" type="email"/><button className="sync-button" onClick={signInAndSync}>Send sign-in link</button><button className="text-button" onClick={syncCurrentAccount}>Sync current account</button>{accountMessage&&<p className="account-message">{accountMessage}</p>}<button className="text-button" onClick={()=>setAccountOpen(false)}>Close</button></div></div>}
  </main>;
}
