import { useMemo } from "react";
import * as THREE from "three";
import { useSurface } from "./Grove";

function Pot({x,z,size}:{x:number;z:number;size:number}){
  const profile=useMemo(()=>[
    [.16,0],[.22,.05],[.31,.23],[.32,.34],[.27,.45],[.13,.55],[.13,.62],[.17,.64],[.16,.67],[.105,.66],[.09,.55],[.21,.42]
  ].map(([r,h])=>new THREE.Vector2(r,h)),[]);
  return <group position={[x,0,z]} scale={size}>
    <mesh castShadow receiveShadow><latheGeometry args={[profile,24]}/><meshStandardMaterial color="#b65d35" roughness={.89}/></mesh>
    {[.3,.36].map(y=><mesh key={y} position-y={y} rotation-x={Math.PI/2}>
      <torusGeometry args={[.315,.008,6,24]}/><meshStandardMaterial color="#ffe2ae"/>
    </mesh>)}
  </group>;
}

function Cart(){
  const timber=useSurface("bark_brown_02",1);
  return <group position={[-4.3,0,1]} rotation-y={.5}>
    <mesh castShadow position-y={.69}><boxGeometry args={[1.66,.18,2.6]}/><meshStandardMaterial {...timber}/></mesh>
    {[-1,1].map(s=><group key={s}>
      <mesh position={[s*.69,.99,0]} castShadow><boxGeometry args={[.1,.46,2.58]}/><meshStandardMaterial {...timber}/></mesh>
      <group position={[s*.98,.65,0]} rotation-y={Math.PI/2}>
        <mesh castShadow><torusGeometry args={[.608,.058,8,40]}/><meshStandardMaterial color="#482a18"/></mesh>
        <mesh rotation-x={Math.PI/2}><cylinderGeometry args={[.138,.138,.28,12]}/><meshStandardMaterial color="#bb7938"/></mesh>
        {Array.from({length:6},(_,i)=><mesh castShadow key={i} rotation-z={i*Math.PI/6}>
          <boxGeometry args={[.05,1.18,.056]}/><meshStandardMaterial color="#814624"/>
        </mesh>)}
      </group>
    </group>)}
    <group position-y={.78}>
      <Pot x={0} z={-.69} size={1.32}/><Pot x={-.26} z={.14} size={.83}/><Pot x={.26} z={.67} size={1}/>
    </group>
  </group>;
}

export function Courtyard(){
  const cloth=useMemo(()=>{
    const geo=new THREE.PlaneGeometry(4.6,3,36,16);
    const p=geo.attributes.position;
    for(let i=0;i<p.count;i++){
      const x=p.getX(i),y=p.getY(i);
      p.setZ(i,.46*Math.cos(x*.7)-.18*Math.cos(y)+.032*Math.sin(x*19));
    }
    geo.computeVertexNormals();
    return geo;
  },[]);
  return <>
    <Cart/>
    <group position={[5.3,0,1.4]} rotation-y={-.95}>
      {[-2,2].flatMap(x=>[-1.25,1.25].map(z=><mesh key={x+":"+z} position={[x,1.52,z]} castShadow>
        <cylinderGeometry args={[.057,.076,3.08,10]}/><meshStandardMaterial color="#633517"/>
      </mesh>))}
      <mesh castShadow geometry={cloth} rotation-x={-Math.PI/2} position-y={2.97}>
        <meshStandardMaterial color="#b22e1a" side={THREE.DoubleSide}/>
      </mesh>
      {Array.from({length:15},(_,i)=><mesh key={i} position={[(i-7)*.3,2.79+.46*Math.cos((i-7)*.21),1.48]} rotation-z={Math.PI}>
        <coneGeometry args={[.158,.33,4]}/><meshStandardMaterial color={i%2?"#ffbf43":"#a32f17"}/>
      </mesh>)}
      {Array.from({length:8},(_,i)=><Pot key={i} x={i%4-1.5} z={i<4?.62:-.42} size={.8+((i*3)%5)*.18}/>)}
    </group>
  </>;
}
