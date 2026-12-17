import {useEffect,useMemo,useRef} from "react";
import {useFrame} from "@react-three/fiber";
import * as T from "three";

// A single emissive texture supplies the warm bloom for the rows of oil lamps.
export function Festival(){
 const lamps=useRef<T.InstancedMesh>(null),silk=useRef<T.InstancedMesh>(null);
 const data=useMemo(()=>{
   const points:T.Vector3[]=[];
   for(const sign of [-1,1]){
     for(let i=0;i<33;i++)points.push(new T.Vector3(sign*5.87,.36,-7+i*.5));
     for(let i=0;i<25;i++)points.push(new T.Vector3(sign*(1.12+i*.44),4.72,-17.4));
     for(let i=0;i<23;i++)points.push(new T.Vector3(sign*12.5,4.64,-16+i*1.4));
     for(let i=0;i<14;i++)points.push(new T.Vector3(sign*2.04,.14,10-i*1.68));
   }
   const c=document.createElement("canvas");c.width=c.height=128;
   const ctx=c.getContext("2d")!,g=ctx.createRadialGradient(64,64,0,64,64,64);
   ["#fffbd3","#ffdf87","#ff9a21a1","#ea571035","#f6530000"].forEach((v,i)=>g.addColorStop([0,.07,.14,.37,1][i],v));
   ctx.fillStyle=g;ctx.fillRect(0,0,128,128);
   const texture=new T.CanvasTexture(c);
   return {points,texture,pose:new T.Object3D()};
 },[]);
 useEffect(()=>()=>data.texture.dispose(),[data]);
 useFrame(({clock,camera})=>{
   const {pose,points}=data,t=clock.elapsedTime;
   if(lamps.current){
     points.forEach((p,i)=>{
       pose.position.copy(p);pose.quaternion.copy(camera.quaternion);
       const k=.83+.14*Math.sin(i+t*8);
       pose.scale.set(k,1.4*k,1);pose.updateMatrix();lamps.current!.setMatrixAt(i,pose.matrix);
     });
     lamps.current.instanceMatrix.needsUpdate=true;
   }
   if(silk.current){
     for(let i=0;i<38;i++){
       const x=(i-18.5)*.65;
       pose.position.set(x,6.4-1.62*Math.abs(Math.cos(x*.24)),-11);
       pose.scale.set(.38,.72,.12);pose.rotation.set(Math.sin(i+t)*.19,0,Math.PI);
       pose.updateMatrix();silk.current.setMatrixAt(i,pose.matrix);
     }
     silk.current.instanceMatrix.needsUpdate=true;
   }
 });
 return <>
   <instancedMesh frustumCulled={false} ref={lamps} args={[undefined,undefined,data.points.length]}>
    <planeGeometry/><meshBasicMaterial map={data.texture} transparent depthWrite={false} blending={T.AdditiveBlending} toneMapped={false}/>
   </instancedMesh>
   <instancedMesh frustumCulled={false} ref={silk} args={[undefined,undefined,38]}>
    <coneGeometry args={[.68,1,4]}/><meshStandardMaterial color="#c63e16" emissive="#662007"/>
   </instancedMesh>
   {[-1,1].map(side=><group key={side}>
    <pointLight position={[side*4.6,1.8,5.5]} color="#ff8c39" intensity={33} distance={11}/>
    <pointLight position={[side*4,2,-8]} color="#ffa34b" intensity={45} distance={14}/>
   </group>)}
 </>;
}
