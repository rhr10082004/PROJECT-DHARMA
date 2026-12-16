import { useMemo, useRef } from "react";
import { useFrame } from "@react-three/fiber";
import * as THREE from "three";
import { useSurface } from "./Grove";

// Repeated carvings share draw calls across all four sides of the court.
function palace(){
  const group=new THREE.Group(), pose=new THREE.Object3D();
  function batch(geometry:THREE.BufferGeometry,capacity:number,metal=false){
    const mesh=new THREE.InstancedMesh(geometry,new THREE.MeshStandardMaterial({
      roughness:metal?.32:.81,metalness:metal?.62:0
    }),capacity);
    mesh.count=0;
    mesh.castShadow=mesh.receiveShadow=true;
    group.add(mesh);
    return (x:number,y:number,z:number,w:number,h:number,d:number,color:string,angle=0)=>{
      pose.position.set(x,y,z);
      pose.scale.set(w,h,d);
      pose.rotation.y=angle;
      pose.updateMatrix();
      mesh.setMatrixAt(mesh.count,pose.matrix);
      mesh.setColorAt(mesh.count++,new THREE.Color(color));
    };
  }
  const slab=batch(new THREE.BoxGeometry(),1700);
  const column=batch(new THREE.CylinderGeometry(.85,1,1,12),800);
  const jewel=batch(new THREE.SphereGeometry(1,10,7),1700,true);
  const cone=batch(new THREE.CylinderGeometry(.06,1,1,12),90,true);
  const arch=batch(new THREE.TorusGeometry(1,.082,7,24,Math.PI),90);
  const cream="#ffdfae",red="#9d4931",ochre="#cc8250",gold="#ffc35b",silk="#a32229";
  for(const side of [-1,1]){
    for(const across of [true,false]){
      // Local coordinates run along each arcade, with positive depth facing the garden.
      const at=(x:number,z:number):[number,number]=>across?[x,side*(18-z)]:[side*(13-z),x-2];
      const box=(x:number,y:number,z:number,w:number,h:number,d:number,c:string)=>{
        const [a,b]=at(x,z);
        slab(a,y,b,across?w:d,h,across?d:w,c);
      };
      const count=across?4:5;
      for(let i=-count;i<=count;i++){
        const x=i*4,[a,b]=at(x,0);
        column(a,2.3,b,.32,4.6,.32,cream);
        for(const y of [.18,.48,.75,3.38,3.75,4.27]){
          const r=y===.18||y===4.27?.57:.42;
          box(x,y,0,r*2,.23,r*2,y===.75||y===3.38?red:ochre);
          column(a,y+.15,b,r,.095,r,gold);
        }
        if(i===count)continue;
        const [u,v]=at(x+2,0);
        arch(u,2.74,v,1.95,1.72,2,cream,across?0:Math.PI/2);
        for(let j=0;j<17;j++){
          const angle=j*Math.PI/16;
          const [m,n]=at(x+2+1.79*Math.cos(angle),0);
          jewel(m,2.74+1.5*Math.sin(angle),n,.14,.14,.14,j%2?gold:ochre);
        }
        box(x+2,4.86,0,4,.62,1.2,red);
        box(x+2,4.58,0,4,.11,1.34,gold);
        box(x+2,5.21,0,4,.23,2.2,cream);
        box(x+2,5.43,0,4,.18,2.35,ochre);
        if(i%2===0){
          for(const sign of [-1,1]){
            box(x+2+sign*1.46,3.04,-.34,.51,3.1,.06,silk);
            box(x+2+sign*1.46,1.61,-.34,.52,.09,.07,gold);
          }
        }
        if(!across||side===1||Math.abs(x+2)>7)continue;
        const levels=Math.abs(x+2)===2?7:4;
        for(let k=0;k<levels;k++){
          const w=4.5-k*.5;
          box(x+2,5.8+k*.65,0,w,.58,w,cream);
          box(x+2,6.1+k*.65,0,w+.25,.15,w+.25,red);
          for(const dx of [-1,0,1])box(x+2+dx*w*.3,5.8+k*.65,w/2,.26,.43,.08,ochre);
        }
        cone(u,6.12+levels*.65,v,.54,1.4,.54,gold);
        jewel(u,6.82+levels*.65,v,.18,.24,.18,gold);
      }
    }
    // Lotus pools flank the processional way.
    const x=side*8;
    slab(x,.025,1,4.2,.07,16,"#166c70");
    for(const sign of [-1,1]){
      slab(x+sign*2.15,.09,1,.24,.22,16.5,cream);
      slab(x,.09,1+sign*8.1,4.3,.22,.26,cream);
    }
    for(let i=0;i<33;i++){
      const u=x+1.56*Math.sin(i*42.2),v=1+7.42*Math.cos(i*3.73);
      column(u,.073,v,.29,.018,.29,"#407648");
      if(i%3)continue;
      for(let j=0;j<8;j++){
        const angle=j*Math.PI/4;
        jewel(u+.09*Math.sin(angle),.135,v+.09*Math.cos(angle),.052,.082,.103,"#ff96aa",angle);
      }
      jewel(u,.18,v,.061,.05,.061,gold);
    }
    for(const offset of [1.85,2,2.26])slab(side*offset,-.002,0,.055,.004,36,offset===2?gold:red);
    for(let i=-22;i<23;i++)slab(side*2.13,.001,i*.8,.15,.005,.15,red,Math.PI/4);
  }
  return group;
}

function lotusInlay(){
  const pattern=new THREE.Group();
  const line=new THREE.LineBasicMaterial({color:"#ffda82"});
  for(let j=0;j<16;j++){
    const points=[];
    for(let i=0;i<=32;i++){
      const a=Math.PI*2*i/32;
      points.push(new THREE.Vector3(.23*Math.sin(a)*(1+.5*Math.cos(a)),0,1.12-.82*Math.cos(a)));
    }
    const petal=new THREE.Line(new THREE.BufferGeometry().setFromPoints(points),line);
    petal.rotation.y=j*Math.PI/8;
    pattern.add(petal);
  }
  return pattern;
}

export function RoyalCourt(){
  const stone=useSurface("sandstone_blocks_05",17);
  const court=useMemo(()=>palace(),[]);
  const pattern=useMemo(()=>lotusInlay(),[]);
  const petals=useRef<THREE.InstancedMesh>(null);
  const pose=useMemo(()=>new THREE.Object3D(),[]);
  useFrame(({clock})=>{
    const mesh=petals.current;
    if(!mesh)return;
    const t=clock.elapsedTime;
    for(let i=0;i<mesh.count;i++){
      pose.position.set(Math.sin(i*23)*10+Math.sin(t+i),8-((i*3.23+t*.52)%8),Math.cos(i*57)*13+Math.sin(t*.54+i));
      pose.rotation.set(i+t,i,t*1.3+i);
      pose.updateMatrix();
      mesh.setMatrixAt(i,pose.matrix);
    }
    mesh.instanceMatrix.needsUpdate=true;
  });
  return <>
    <primitive object={court}/>
    <mesh receiveShadow rotation-x={-Math.PI/2} position-y={-.012}>
      <planeGeometry args={[86,86]}/><meshStandardMaterial {...stone} color="#ffdeaf" roughness={.56}/>
    </mesh>
    <mesh receiveShadow position={[0,-.006,0]} rotation-x={-Math.PI/2}>
      <planeGeometry args={[3.6,36]}/><meshStandardMaterial color="#942837" roughness={.88}/>
    </mesh>
    <group position={[0,.004,3]}>
      <primitive object={pattern}/>
      {[.26,1.96,2.04].map(r=><mesh key={r} rotation-x={-Math.PI/2}>
        <ringGeometry args={[r,r+.028,80]}/><meshStandardMaterial color="#ffd688"/>
      </mesh>)}
    </group>
    <instancedMesh ref={petals} args={[undefined,undefined,160]} frustumCulled={false}>
      <sphereGeometry args={[.031,5,3]}/><meshBasicMaterial color="#ffb749"/>
    </instancedMesh>
  </>;
}
