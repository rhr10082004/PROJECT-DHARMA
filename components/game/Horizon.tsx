import { useMemo, useRef } from "react";
import { useFrame } from "@react-three/fiber";
import { useSurface } from "./Grove";
import * as THREE from "three";

// The dome follows the camera so the sun stays on the horizon during exploration.
const skyFragment = `
uniform float hour;
uniform float rain;
varying vec3 ray;
float hash(vec2 p){return fract(sin(dot(p,vec2(73.2,19.7)))*31227.1);}
float noise2(vec2 p){
  vec2 cell=floor(p),f=fract(p);
  f=f*f*(3.-2.*f);
  return mix(mix(hash(cell),hash(cell+vec2(1.,0.)),f.x),
    mix(hash(cell+vec2(0.,1.)),hash(cell+vec2(1.)),f.x),f.y);
}
void main(){
  vec3 view=normalize(ray);
  float elevation=max(0.,view.y);
  vec3 sky=mix(vec3(1.36,.71,.34),vec3(.06,.27,.46),smoothstep(.04,.47,elevation));
  vec2 uv=view.xz*3./max(elevation,.1);
  uv.x+=hour*.36;
  float clouds=noise2(uv)*.5+noise2(uv*2.2)*.25+noise2(uv*4.5)*.15+noise2(uv*9.)*.1;
  sky=mix(sky,vec3(1.38,.94,.62),.56*smoothstep(.46,.78,clouds)*smoothstep(.06,.21,elevation));
  float sun=distance(view,normalize(vec3(.225,.27,-1.)));
  sky+=vec3(1.,.55,.14)*(.044/(.016+sun)+5.*(1.-smoothstep(.029,.033,sun)));
  float day=smoothstep(-.24,.48,cos(hour));
  vec3 dusk=vec3(.012,.026,.075)+vec3(.045,.075,.11)*(1.-elevation);
  float stars=step(.998,hash(floor(view.xy*430.)))*smoothstep(.1,.5,elevation);
  float moon=distance(view,normalize(vec3(.27,.465,-1.)));
  float halo=.035/(.025+moon);
  dusk+=vec3(1.,.52,.21)*(halo*.45+3.*(1.-smoothstep(.102,.105,moon)));
  sky=mix(dusk+vec3(stars),sky,day);
  gl_FragColor=vec4(mix(sky,vec3(.24,.29,.34)*(.3+.7*day),rain*.85),1.);
  #include <tonemapping_fragment>
  #include <colorspace_fragment>
}`;

function skyline(surface:ReturnType<typeof useSurface>){
  const city=new THREE.Group();
  const transform=new THREE.Object3D();
  function batch(geometry:THREE.BufferGeometry){
    const mesh=new THREE.InstancedMesh(geometry,new THREE.MeshStandardMaterial({roughness:.9,...surface}),2400);
    mesh.count=0;city.add(mesh);
    return (x:number,y:number,z:number,w:number,h:number,d:number,color:string)=>{
      transform.position.set(x,y,z);transform.scale.set(w,h,d);transform.updateMatrix();
      mesh.setMatrixAt(mesh.count,transform.matrix);mesh.setColorAt(mesh.count++,new THREE.Color(color));
    };
  }
  const block=batch(new THREE.BoxGeometry());
  const finial=batch(new THREE.CylinderGeometry(.04,.5,1,12));
  const wall="#ffddae", roof="#a25032", gold="#ffc96a";
  const column=batch(new THREE.CylinderGeometry(.42,.5,1,10));
  const arch=batch(new THREE.TorusGeometry(.5,.085,6,16,Math.PI));
  for(let i=-10;i<=10;i++){
    const x=i*6.1,z=-46+Math.cos(i*1.72)*5;
    const height=2.6+Math.abs(Math.sin(i*73))*3+(i===0?6:0);
    block(x,height/2-2,z,5.6,height+4,6,wall);
    block(x,height,z,5.9,.4,6.6,roof);
    for(let level=0;level<height-3;level+=3){
      block(x,level,z,6.2,.24,6.6,roof);
      for(let k=-1;k<=1;k++){
        block(x+k*1.55,level+1.04,z+3.06,.92,2.08,.2,"#322023");
        arch(x+k*1.55,level+2.06,z+3.23,1.1,1.15,1.7,gold);
        for(const sign of [-1,1])column(x+k*1.55+sign*.55,level+1,z+3.23,.17,2.1,.17,wall);
      }
    }
    for(let k=-2;k<=2;k++){
      block(x+k,height-1.65,z+3.04,.43,1.9,.1,"#241d20");
      block(x+k,height-.54,z+3.08,.8,.19,.21,gold);
    }
    for(const s of [-1,1]){
      block(x+s*2.44,height/2,z+3,.34,height,.54,"#c99963");
      block(x+s*2.44,height+.4,z+3,.58,.62,.66,roof);
    }
    const tiers=i===0?10:4+Math.round(2*Math.sin(i*2));
    for(let j=0;j<tiers;j++){
      const size=(1-j/tiers)*(i===0?6:4.8)+.8;
      const y=height+j*.67;
      block(x,y+.33,z,size,.68,size,wall);
      block(x,y+.65,z,size+.42,.16,size+.42,roof);
      for(const side of [-1,0,1])block(x+side*size*.37,y+.36,z+size*.5,.19,.47,.18,gold);
    }
    const peak=height+tiers*.67;
    finial(x,peak+.82,z,1.35,1.7,1.35,gold);
    block(x,peak+2,z,.065,2.6,.065,roof);
    block(x+.83,peak+2.98,z,1.66,.5,.07,"#d63c0e");
  }
  return city;
}

function ridge(layer:number){
  const columns=768,rows=27;
  const terrain=new THREE.PlaneGeometry(1,1,columns,rows);
  const p=terrain.attributes.position;
  const colors=[];
  const mist=new THREE.Color("#efc7a0");
  const summit=new THREE.Color(layer?"#a28c83":"#5b6868");
  for(let i=0;i<p.count;i++){
    const a=(i%(columns+1))*2*Math.PI/columns;
    const t=Math.floor(i/(columns+1))/rows;
    // Keep the foothills behind even the outermost palace towers.
    const r=84+layer*18+t*22;
    const crest=17+layer*11+Math.sin(a*11+layer)*6+Math.sin(a*27)*2.4+Math.sin(a*53)*1.4;
    const folds=Math.cos(a*42+4*t)+Math.sin(a*83+3*t)*.52+Math.sin(a*164+t*14)*.27;
    const h=-3+(crest+3)*t+folds*(1.7-t)+.23*Math.cos(243*a-17*t);
    p.setXYZ(i,Math.sin(a)*r,h,Math.cos(a)*r);
  }
  terrain.computeVertexNormals();
  const normals=terrain.attributes.normal;
  for(let i=0;i<p.count;i++){
    const sun=Math.abs(normals.getX(i)*.4+normals.getY(i)*.42-normals.getZ(i)*.82);
    const tint=summit.clone().multiplyScalar(.6+sun*.81);
    colors.push(...mist.clone().lerp(tint,THREE.MathUtils.smoothstep(p.getY(i),-3,layer?21:13)).toArray());
  }
  terrain.setAttribute("color",new THREE.Float32BufferAttribute(colors,3));
  return terrain;
}

function flight(){
  const birds=new THREE.Group();
  const wing=new THREE.BufferGeometry();
  wing.setAttribute("position",new THREE.Float32BufferAttribute([0,0,0,.68,.07,-.14,.18,0,.14],3));
  const material=new THREE.MeshBasicMaterial({color:"#392820",side:THREE.DoubleSide});
  for(let i=0;i<11;i++){
    const bird=new THREE.Group();
    bird.position.set(i*1.28,Math.sin(i*43)*.8,Math.abs(i-5)*1.37);
    for(const s of [-1,1]){
      const mesh=new THREE.Mesh(wing,material);
      mesh.scale.x=s;bird.add(mesh);
    }
    birds.add(bird);
  }
  return birds;
}

export function Horizon({kingdom,evening=false}:{kingdom:boolean;evening?:boolean}){
  const shader=useRef<THREE.ShaderMaterial>(null);
  const atmosphere=useMemo(()=>({hour:{value:0},rain:{value:0}}),[]);
  const sky=useRef<THREE.Mesh>(null);
  const sandstone=useSurface("sandstone_blocks_05",2);
  const city=useMemo(()=>skyline(sandstone),[sandstone]);
  const ranges=useMemo(()=>[ridge(0),ridge(1)],[]);
  const flock=useMemo(()=>flight(),[]);
  const rain=useRef<THREE.LineSegments>(null);
  const drops=useMemo(()=>{
    const points=[];
    for(let i=0;i<760;i++){
      const x=(i*17.7187)%28-14,y=(i*8.709)%17,z=(i*31.3251)%28-14;
      points.push(x,y,z,x+.055,y-.38,z);
    }
    return new Float32Array(points);
  },[]);
  const dust=useRef<THREE.Points>(null);
  const motes=useMemo(()=>Float32Array.from({length:900},(_,i)=>{
    const h=Math.sin(i*472.13)*43758.5453;
    return (h-Math.floor(h)-.5)*(i%3===1?8:32);
  }),[]);
  useFrame(({camera,clock,scene})=>{
    const t=clock.elapsedTime;
    const hour=t*.016+(evening?2.02:0);
    const storm=THREE.MathUtils.smoothstep(Math.sin(t*.046-1),.45,.92);
    if(rain.current){
      rain.current.visible=storm>.02;
      rain.current.position.set(camera.position.x,0,camera.position.z);
      const attr=rain.current.geometry.attributes.position;
      if(rain.current.visible){
        for(let i=0;i<attr.count;i+=2){
          const y=(drops[3*i+1]+17-(t*13)%17)%17;
          attr.setY(i,y);attr.setY(i+1,y-.38);
        }
        attr.needsUpdate=true;
        (rain.current.material as THREE.LineBasicMaterial).opacity=storm*.33;
      }
    }
    if(shader.current){
      shader.current.uniforms.hour.value=hour;
      shader.current.uniforms.rain.value=storm;
    }
    const sun=scene.getObjectByName("dharma-sun") as THREE.DirectionalLight;
    const day=THREE.MathUtils.smoothstep(Math.cos(hour),-.24,.48);

    if(sun){
      sun.intensity=(.68+day*3.72)*(1-.52*storm);
      sun.position.x=9+18*Math.sin(t*.016);
      sun.color.setRGB(.39+.61*day,.56+.2*day,1-.48*day);
    }
    if(scene.fog instanceof THREE.FogExp2&&evening)scene.fog.color.setRGB(.018+.56*day,.037+.37*day,.084+.18*day);
    scene.environmentIntensity=.17+.48*day;
    if(scene.fog instanceof THREE.FogExp2)scene.fog.density=.022+.017*storm+.005*(1-day);
    sky.current?.position.copy(camera.position);
    flock.position.set(((t*2+21)%90)-48,10+Math.sin(t*.38),-20);
    flock.children.forEach((bird,i)=>bird.children.forEach(wing=>{
      wing.rotation.z=wing.scale.x*(.18+Math.sin(t*6+i*1.8)*.48);
    }));
    if(dust.current){
      dust.current.rotation.y=t*.03;
      dust.current.position.y=3+Math.sin(t*.46)*.48;
    }
  });
  return <>
      <mesh ref={sky} scale={200} renderOrder={-5}>
        <sphereGeometry args={[1,48,24]}/>
        <shaderMaterial ref={shader} uniforms={atmosphere} side={THREE.BackSide} depthWrite={false}
          vertexShader="varying vec3 ray; void main(){ray=position;gl_Position=projectionMatrix*modelViewMatrix*vec4(position,1.);}"
          fragmentShader={skyFragment}/>
      </mesh>
    {kingdom&&<>
      <mesh rotation-x={-Math.PI/2} position-y={-.85}>
        <circleGeometry args={[110,64]}/><meshStandardMaterial color="#78674a"/>
      </mesh>
      {ranges.map((g,i)=><mesh key={i} geometry={g}>
        <meshBasicMaterial side={THREE.DoubleSide} fog={false} vertexColors/>
      </mesh>)}
      <primitive object={city}/>
    </>}
    <lineSegments ref={rain} frustumCulled={false}>
      <bufferGeometry><bufferAttribute attach="attributes-position" args={[drops.slice(),3]}/></bufferGeometry>
      <lineBasicMaterial transparent depthWrite={false} color="#b4d6ec"/>
    </lineSegments>
    <primitive object={flock}/>
    <points ref={dust}>
      <bufferGeometry><bufferAttribute attach="attributes-position" args={[motes,3]}/></bufferGeometry>
      <pointsMaterial color="#ffdf91" size={.032} transparent opacity={.74} depthWrite={false} blending={THREE.AdditiveBlending}/>
    </points>
  </>;
}
