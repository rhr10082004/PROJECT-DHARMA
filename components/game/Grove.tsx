import {useEffect} from "react";
import {sites} from "@/game/travel";
import {garden as gardens,trunks,type Solid} from "@/game/lands";
import { useMemo } from "react";
import { useFrame } from "@react-three/fiber";
import { useTexture } from "@react-three/drei";
import * as THREE from "three";

export function useSurface(id:string, repeat:number){
  const [albedo,normal]=useTexture(["Diffuse","nor_gl"].map(type=>"/assets/"+id+"_"+type+".jpg"));
  const surface=useMemo(()=>{
    const map=albedo.clone(),normalMap=normal.clone();
    map.colorSpace=THREE.SRGBColorSpace;
    for(const texture of [map,normalMap]){
      texture.wrapS=texture.wrapT=THREE.RepeatWrapping;
      texture.repeat.set(repeat,repeat);
      texture.anisotropy=4;
    }
    return {map,normalMap};
  },[albedo,normal,repeat]);
  useEffect(()=>()=>{surface.map.dispose();surface.normalMap.dispose()},[surface]);
  return surface;
}

function generator(){
  let seed=73517;
  return ()=> (seed=seed*16807%2147483647)/2147483647;
}

// One transparent branch silhouette, reused at varying angles throughout the grove.
function makeSpray(){
  const canvas=document.createElement("canvas");
  canvas.width=canvas.height=512;
  const c=canvas.getContext("2d")!;
  const rand=generator();
  for(let j=0;j<13;j++){
    const angle=j*2.4, radius=180* Math.sqrt((j+1)/13);
    const x=256+Math.cos(angle)*radius,y=256+Math.sin(angle)*radius;
    c.strokeStyle="#524625";c.lineWidth=3;
    c.beginPath();c.moveTo(256,256);c.lineTo(x,y);c.stroke();
    for(let k=0;k<32;k++){
      const dx=rand()*132-66,dy=rand()*112-56;
      c.save();c.translate(x+dx,y+dy);c.rotate(Math.atan2(dy,dx)+rand()*.8);
      c.fillStyle="hsl("+(61+rand()*32)+",42%,"+(19+rand()*36)+"%)";
      c.beginPath();c.moveTo(-20,0);c.quadraticCurveTo(-3,-16,23,0);
      c.quadraticCurveTo(-2,15,-20,0);c.fill();c.restore();
    }
  }
  const texture=new THREE.CanvasTexture(canvas);
  texture.colorSpace=THREE.SRGBColorSpace;
  return texture;
}

function createGrove(bark:ReturnType<typeof useSurface>,stone:ReturnType<typeof useSurface>,garden:boolean){
  const solids:Solid[]=[];
  const paths=sites.flat();
  const reserved=(x:number,z:number)=>Math.abs(x)<4||paths.some(o=>Math.hypot(x-o.x,z-o.z)<2.7);
  const rand=generator(),group=new THREE.Group();
  const up=new THREE.Vector3(0,1,0);
  const obj=new THREE.Object3D();
  function batch(geometry:THREE.BufferGeometry,material:THREE.Material,max:number){
    const mesh=new THREE.InstancedMesh(geometry,material,max);
    mesh.count=0;mesh.castShadow=mesh.receiveShadow=true;group.add(mesh);
    return (color:number)=>{
      obj.updateMatrix();mesh.setMatrixAt(mesh.count,obj.matrix);
      mesh.setColorAt(mesh.count++,new THREE.Color(color));
    };
  }
  const wood=batch(new THREE.CylinderGeometry(.45,1,1,10),new THREE.MeshStandardMaterial({...bark,roughness:1}),1200);
  const leaves=new THREE.MeshStandardMaterial({
    map:makeSpray(),alphaTest:.38,side:THREE.DoubleSide,roughness:1
  });
  const breeze={value:0};
  leaves.onBeforeCompile=shader=>{
    shader.uniforms.breeze=breeze;
    shader.vertexShader="uniform float breeze;\n"+shader.vertexShader.replace("#include <begin_vertex>",`
      #include <begin_vertex>
      float phase = breeze + dot(instanceMatrix[3].xz,vec2(.43,.27));
      transformed.z += (.046*sin(phase)+.018*sin(phase*2.4+position.x*5.))*length(position.xy);
    `);
  };
  const leaf=batch(new THREE.PlaneGeometry(1,1,3,3),leaves,2400);
  const rock=batch(new THREE.DodecahedronGeometry(1,1),new THREE.MeshStandardMaterial({...stone,roughness:1}),650);
  function branch(a:THREE.Vector3,b:THREE.Vector3,r:number){
    obj.position.lerpVectors(a,b,.5);
    obj.quaternion.setFromUnitVectors(up,b.clone().sub(a).normalize());
    obj.scale.set(r,a.distanceTo(b)*1.05,r);
    wood(0xcac1ac);
  }
  for(let i=0;i<76;i++){
    const angle=i*2.4,radius=i<12?10+rand()*4:16+rand()*19;
    const x=garden?(i%2?1:-1)*(i<16?16:8+(i%4)*2):Math.cos(angle)*radius;
    const z=garden?(i<16?-17+Math.floor(i/2)*4.9:(i<22?-22:23)):Math.sin(angle)*radius;
    if(garden&&i>=28)break;
    if(Math.abs(x)<4 || Math.abs(x+18)<3 || (x< -4&&x> -10&&z< -7&&z> -17))continue;
    const height=garden?5+rand()*2:5+rand()*6, width=.25+rand()*.35;
    if(reserved(x,z))continue;
    solids.push({x,z,r:width+.34});
    const base=new THREE.Vector3(x,-.4,z);
    const fork=new THREE.Vector3(x+rand()-.5,height*.48,z+rand()-.5);
    branch(base,fork,width);
    for(let k=0;k<5;k++){
      const a=k*1.257+i,dx=Math.cos(a),dz=Math.sin(a);
      branch(new THREE.Vector3(x,.7,z),new THREE.Vector3(x+dx*width*3,-.12,z+dz*width*3),width*.55);
      const bend=fork.clone().add(new THREE.Vector3(dx*1.25,height*.19,dz*1.25));
      const end=bend.clone().add(new THREE.Vector3(dx*1.1,height*(.07+rand()*.34),dz*1.1));
      branch(fork,bend,width*.5);branch(bend,end,width*.29);
      for(let n=0;n<6;n++){
        obj.position.copy(end).add(new THREE.Vector3(rand()*2-1,rand()*1.8-.8,rand()*2-1));
        obj.rotation.set(rand()*Math.PI,rand()*Math.PI,rand()*Math.PI);
        obj.scale.setScalar(2.5+rand()*2.3);
        leaf(n%2?0xfdf6c2:0x99b781);
      }
    }
  }
  for(let i=0;!garden&&i<640;i++){
    const x=rand()*56-28,z=rand()*54-27;
    if(Math.hypot(x-6,z+8)<2 || Math.hypot(x+7,z+14)<4)continue;
    const r=Math.abs(x)<3?.02+rand()*.07:Math.pow(rand(),3)*1.5+.1;
    if(r>.48&&reserved(x,z))continue;
    if(r>.48)solids.push({x,z,r:r*1.22+.23});
    obj.position.set(x,-r*.28,z);obj.scale.set(r*1.5,r*.84,r);
    obj.rotation.set(rand(),rand()*6,rand()*.5);
    rock(i%3?0x988875:0x848468);
  }
  // Wildflowers gather in patches on the verges, leaving the middle of the path open.
  const flower=batch(new THREE.IcosahedronGeometry(1),new THREE.MeshStandardMaterial({roughness:.85}),1000);
  const stem=batch(new THREE.CylinderGeometry(.005,.009,1,4),new THREE.MeshStandardMaterial(),1000);
  for(let patch=0;patch<68;patch++){
    const side=patch%2?1:-1,z=rand()*37-22;
    const x=garden?side*(10.8+rand()*.6):side*(2.2+rand()*5)+1.2*Math.sin(z*.4);
    for(let j=0;j<13;j++){
      const h=.12+rand()*.26;
      obj.position.set(x+rand()*1.5-.75,h*.5-.01,z+rand()*1.5-.75);
      obj.rotation.set(0,rand()*6,0);obj.scale.set(1,h,1);
      stem(0x516536);
      obj.position.y=h-.01;
      obj.scale.set(.048,.032,.047);
      flower(patch%3===0?0xffedd6:patch%3===1?0xff9c21:0xc44028);
    }
  }
  return {group,solids,updateWind(seconds:number){breeze.value=seconds*1.45;}};
}

export function Grove({garden=false}:{garden?:boolean}){
  const bark=useSurface("bark_brown_02",1);
  const stone=useSurface("rock_ground",1);
  const grove=useMemo(()=>createGrove(bark,stone,garden),[bark,stone,garden]);
  useEffect(()=>{
    const list=garden?gardens:trunks;
    list.splice(0,list.length,...grove.solids);
    return ()=>{
      list.length=0;
      for(const mesh of grove.group.children)if(mesh instanceof THREE.InstancedMesh){
        mesh.geometry.dispose();
        mesh.material.map?.dispose();
        mesh.material.dispose();
        mesh.dispose();
      }
    };
  },[grove,garden]);
  useFrame(({clock})=>grove.updateWind(clock.elapsedTime));
  return <primitive object={grove.group}/>;
}

export function Shrine(){
  const surface=useSurface("sandstone_blocks_05",1);
  const stone=useMemo(()=>new THREE.MeshStandardMaterial({...surface,color:"#dfc2a1",roughness:.92}),[surface]);
  return <group position={[-7,0,-14]}>
    {[-2,2].map(x=><group key={x} position={[x,0,0]}>
      <mesh castShadow material={stone} position={[0,2.35,0]}><cylinderGeometry args={[.37,.46,4.7,12]}/></mesh>
      {[0,.23,.45,.73,1.3,3.65,4,4.26,4.5].map((y,i)=>
        <mesh key={y} castShadow material={stone} position={[0,y,0]} rotation-y={Math.PI/4}>
          <cylinderGeometry args={[.52+Math.abs(i-4)*.085,.55+Math.abs(i-4)*.085,.21,4]}/>
        </mesh>)}
      <mesh position={[0,2.7,.43]}><boxGeometry args={[.41,2.45,.035]}/><meshStandardMaterial color="#993221"/></mesh>
      {[-.17,.17].map(s=><mesh key={s} position={[s,2.7,.455]}><boxGeometry args={[.025,2.45,.02]}/><meshStandardMaterial color="#ffbf46"/></mesh>)}
    </group>)}
    {[6.6,6,6.4,5.7,5.2,4.5,3.8,3.2,2.4,1.6,.9].map((w,i)=>
      <mesh key={i} castShadow receiveShadow material={stone} position={[0,4.77+i*.29,0]}>
        <boxGeometry args={[w,.31,1.3+w*.18]}/>
      </mesh>)}
    {[-2,-1,0,1,2].map(x=><mesh key={x} position={[x,5.1,1.26]} rotation-x={Math.PI/2}>
      <cylinderGeometry args={[.21,.21,.14,8]}/><meshStandardMaterial color="#d99641" metalness={.35}/>
    </mesh>)}
    <mesh position={[0,8.14,0]}><coneGeometry args={[.36,1,12]}/><meshStandardMaterial color="#e19b37"/></mesh>
  </group>;
}
