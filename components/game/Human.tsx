import {useEffect} from "react";
import { useMemo } from "react";
import { useFrame } from "@react-three/fiber";
import { useTexture } from "@react-three/drei";
import * as THREE from "three";
import { useGameStore } from "@/game/store";
import { currentBeat } from "@/content/story";
import { regalia } from "./Regalia";

export function motion(){
  return {archer:false,speed:0, guard:false, air:false, dodge:0, hit:0, strike:0, heavy:false, side:1, heal:0,
    draw:0,follow:0,tip:new THREE.Vector3(),aimPitch:0};
}
type Role = "hero" | "rival" | "sage" | "hanuman" | "king" | "brother";
type Motion = ReturnType<typeof motion>;

// Solve in chest space. The elbow hint keeps both joints on the same side of
// the bend throughout the blend, even close to full extension.
function reachHand(arm:THREE.Group,elbow:THREE.Group,target:THREE.Vector3,hint:THREE.Vector3,blend:number){
  const down=new THREE.Vector3(0,-1,0);
  const axis=target.sub(arm.position);
  const d=THREE.MathUtils.clamp(axis.length(),.03,.614);
  axis.normalize();
  const along=(.305**2-.31**2+d*d)/(2*d);
  const offset=hint.addScaledVector(axis,-hint.dot(axis)).normalize()
    .multiplyScalar(Math.sqrt(Math.max(0,.305**2-along**2)));
  const upper=offset.addScaledVector(axis,along);
  const lower=axis.multiplyScalar(d).sub(upper);
  const shoulder=new THREE.Quaternion().setFromUnitVectors(down,upper.normalize());
  const forearm=new THREE.Quaternion().setFromUnitVectors(down,lower.normalize());
  arm.quaternion.slerp(shoulder,blend);
  elbow.quaternion.slerp(shoulder.invert().multiply(forearm),blend);
}

// Tapered cross sections with longitudinal fabric pleats.
function garment(profile:[number,number][],folds:number){
  const geometry=new THREE.LatheGeometry(profile.map(([r,y])=>new THREE.Vector2(r,y)),64);
  const p=geometry.attributes.position;
  for(let i=0;i<p.count;i++){
    const a=Math.atan2(p.getX(i),p.getZ(i));
    const fold=1+.044*Math.sin(folds*a+2*p.getY(i))+.019*Math.cos(2*folds*a);
    p.setXYZ(i,p.getX(i)*fold,p.getY(i),p.getZ(i)*fold);
  }
  geometry.computeVertexNormals();
  return geometry;
}

// Sculpt the nose, cheeks, brow, lips and chin in the same continuous surface.
function faceGeometry(){
  const g=new THREE.SphereGeometry(1,80,64);
  const p=g.attributes.position;
  for(let i=0;i<p.count;i++){
    const u=p.getX(i),v=p.getY(i),depth=p.getZ(i);
    const x=u*.121*(1-.23*Math.max(0,-v)),y=v*.167;
    const bump=(cx:number,cy:number,w:number,h:number)=>
      Math.exp(-(((Math.abs(x)-cx)/w)**2+((y-cy)/h)**2));
    const relief=.014*bump(.047,.024,.037,.011)-.009*bump(.044,.003,.023,.013)
      +.013*bump(.06,-.032,.032,.021)+.021*bump(0,-.017,.012,.046)
      +.024*bump(0,-.045,.017,.014)+.014*bump(.013,-.05,.011,.008)
      +.021*bump(0,-.082,.054,.03)+.045*bump(0,-.125,.042,.029);
    p.setXYZ(i,x,y,depth*.132+Math.min(1,Math.max(0,depth*2))*relief);
  }
  g.computeVertexNormals();
  return g;
}

function makeRig(role:Role,weave:THREE.Texture){
  const elder=role==="sage"||role==="king", hero=role==="hero";
  const vanara=role==="hanuman";
  const skin=vanara?"#ad6944":elder?"#a86240":hero?"#bb7047":"#8b4934";
  const hair=elder?"#d4c7b6":"#20151a";
  const cloth=role==="king"?"#762237":role==="brother"?"#406447":vanara?"#be461a":hero?"#17445b":elder?"#db6723":"#762237";
  const prince=hero||role==="brother";
  const trim=hero?"#c33518":role==="brother"?"#d8993d":elder?"#ffca70":"#323048";
  const gold="#e9aa45";
  const root=new THREE.Group();
  const shade=new THREE.PlaneGeometry(1.05,.66,18,14);
  const shadeColor=[];
  for(let i=0;i<shade.attributes.position.count;i++){
    const x=shade.attributes.position.getX(i),y=shade.attributes.position.getY(i);
    shadeColor.push(0,0,0,.48*Math.max(0,1-(x/.52)**2-(y/.33)**2)**2);
  }
  shade.setAttribute("color",new THREE.Float32BufferAttribute(shadeColor,4));
  const contact=new THREE.Mesh(shade,new THREE.MeshBasicMaterial({transparent:true,vertexColors:true,depthWrite:false}));
  contact.rotation.x=-Math.PI/2;
  root.add(contact);
  const ball=new THREE.SphereGeometry(1,hero?24:14,hero?18:10);
  const materials=new Map<string,THREE.MeshStandardMaterial>();
  function joint(parent:THREE.Object3D,x:number,y:number,z=0){
    const g=new THREE.Group();
    parent.add(g); g.position.set(x,y,z); return g;
  }
  function shape(parent:THREE.Object3D,color:string,x:number,y:number,z:number,w:number,h:number,d:number,geometry:THREE.BufferGeometry=ball){
    if(!materials.has(color)) materials.set(color,new THREE.MeshStandardMaterial({
      color,roughness:color===gold?.29:color===skin?.61:.78,metalness:color===gold?.78:0,
      normalMap:color===cloth||color===trim?weave:null,
      normalScale:new THREE.Vector2(.48,.48)
    }));
    const mesh=new THREE.Mesh(geometry,materials.get(color));
    mesh.scale.set(w,h,d);mesh.position.set(x,y,z);mesh.castShadow=true;mesh.receiveShadow=true;
    parent.add(mesh);return mesh;
  }
  function band(parent:THREE.Object3D,color:string,y:number,r:number,h:number,depth=r){
    return shape(parent,color,0,y,0,r,h,depth,new THREE.CylinderGeometry(1,1,1,24));
  }
  const hips=joint(root,0,.95);
  const chest=joint(hips,0,.08);
  const head=joint(chest,0,.64,.015);
  head.scale.setScalar(.84);
  const monkeyTail=joint(hips,0,0,-.1);
  if(vanara){
    const curve=new THREE.CatmullRomCurve3([[0,0,0],[.18,-.16,-.34],[.46,.06,-.5],[.51,.63,-.48],[.42,.78,-.32],[.34,.68,-.33]].map(([x,y,z])=>new THREE.Vector3(x,y,z)));
    shape(monkeyTail,skin,0,0,0,1,1,1,new THREE.TubeGeometry(curve,36,.033,10,false));
    shape(head,"#dba276",0,-.076,.123,.098,.073,.068);
    shape(head,"#442620",0,-.045,.182,.036,.018,.014);
    shape(head,gold,0,.176,-.018,.146,.155,.15,new THREE.ConeGeometry(1,1.8,16));
  }
  shape(hips,cloth,0,0,0,.212,.18,.155);
  shape(chest,cloth,0,0,0,1,1,.66,garment([
    [.19,-.045],[.178,.09],[.19,.18],[.234,.31],[.245,.38],[.19,.438],[.087,.47],[0,.47]
  ],18));
  shape(chest,skin,0,.49,0,.073,.14,.078);
  // Sweep the fabric from the left hip over the opposite shoulder and down the back.
  const drape=new THREE.CatmullRomCurve3([
    [-.155,.015,.087],[-.093,.112,.136],[.025,.268,.172],[.129,.398,.142],
    [.172,.463,.066],[.178,.468,-.025],[.135,.409,-.135],
    [.025,.268,-.172],[-.093,.112,-.136],[-.155,.015,-.087]
  ].map(([x,y,z])=>new THREE.Vector3(x,y,z)));
  function ribbon(offset:number,width:number,lift:number,color:string){
    const geo=new THREE.PlaneGeometry(1,1,12,48);
    const p=geo.attributes.position;
    for(let i=0;i<p.count;i++){
      const t=.5-p.getY(i),u=offset+width*p.getX(i);
      const center=drape.getPoint(t),tangent=drape.getTangent(t);
      const across=new THREE.Vector3(.83,-.56,0);
      across.addScaledVector(tangent,-across.dot(tangent)).normalize();
      const normal=across.clone().cross(tangent).normalize();
      center.addScaledVector(across,u).addScaledVector(normal,.006+lift+.004*Math.cos(210*u)-1.45*u*u);
      p.setXYZ(i,center.x,center.y,center.z);
    }
    geo.computeVertexNormals();
    const strip=shape(chest,color,0,0,0,1,1,1,geo);
    strip.material.side=THREE.DoubleSide;
  }
  ribbon(0,.125,0,trim);
  for(const s of [-1,1])ribbon(s*.053,.009,.003,gold);
  shape(chest,gold,.034,.278,.178,.044,.046,.015);
  shape(chest,"#23b7ae",.034,.278,.19,.024,.027,.01);
  band(hips,trim,.072,.211,.108,.162);
  for(const y of [.034,.112])band(hips,gold,y,.216,.016,.164);
  shape(hips,gold,0,.07,.165,.06,.063,.02);
  const tail=joint(hips,-.14,.05,-.115);
  shape(tail,trim,0,-.29,0,.067,.31,.014,new THREE.BoxGeometry(2,2,2));
  for(const y of [-.55,-.575])shape(tail,gold,0,y,-.015,.067,.006,.003,new THREE.BoxGeometry(2,2,2));
  // Head faces local +Z.
  shape(head,skin,0,0,0,1,1,1,faceGeometry());
  shape(head,"#804031",0,-.081,.137,.032,.006,.005);
  shape(head,"#9f5444",0,-.09,.135,.029,.006,.005);
  shape(head,hair,0,.067,-.034,.144,.144,.151);
  shape(head,hair,0,.18,-.084,.093,.096,.097);
  for(let i=-8;i<=8;i++){
    const x=i*.014,len=.245-.008*Math.abs(i)+.018*Math.sin(3*i);
    const curve=new THREE.CatmullRomCurve3([
      new THREE.Vector3(x*.6,.158,-.062),new THREE.Vector3(x,.04,-.154+5*x*x),
      new THREE.Vector3(x*1.12,-.106,-.16+4*x*x),new THREE.Vector3(x*.93+.011*Math.sin(i),-len,-.196+2*x*x)
    ]);
    shape(head,i%3?hair:elder?"#c2b0a0":"#342320",0,0,0,1,1,1,new THREE.TubeGeometry(curve,12,.022,7,false));
  }
  const circlet=band(head,hero?gold:trim,.106,.145,.032,.15);
  circlet.position.z=-.024;
  if(role==="king"){
    band(head,gold,.17,.15,.09);
    band(head,gold,.23,.116,.05);
    shape(head,"#a52332",0,.17,.15,.026,.038,.013);
  }
  shape(head,gold,0,.098,.129,.021,.035,.008);
  shape(head,"#ee632d",0,.051,.129,.008,.026,.005);
  if(!hero)shape(head,hair,0,-.124,.064,.109,elder?.176:.059,.078);
  const eyes:THREE.Group[]=[];
  for(const s of [-1,1]){
    shape(head,skin,s*.123,-.014,0,.027,.044,.024);
    shape(head,gold,s*.133,-.068,.014,1,1,1,new THREE.TorusGeometry(.018,.004,7,20));
    const eye=joint(head,s*.044,.002,.117);
    eye.rotation.y=s*.34;
    eyes.push(eye);
    shape(eye,"#ead6bf",0,0,0,.022,.007,.006);
    shape(eye,"#251615",0,0,.005,.007,.007,.003);
    shape(eye,"#fff9de",.002,.003,.008,.0015,.0015,.001);
    shape(eye,hair,0,.006,0,.023,.002,.005);
    shape(head,hair,s*.046,.024,.131,.032,.005,.005).rotation.y=s*.42;
    shape(head,hair,s*.098,.004,-.093,.051,.168,.071);
  }
  const limbs=[-1,1].map(s=>{
    const arm=joint(chest,s*.235,.366);
    shape(arm,skin,0,0,0,1,1,1.08,garment([[0,-.361],[.048,-.33],[.057,-.28],[.074,-.18],[.076,-.1],[.071,0],[0,.055]],0));
    shape(arm,cloth,0,-.006,0,.086,.093,.098);
    band(arm,gold,-.126,.084,.034);
    const elbow=joint(arm,0,-.305);
    shape(elbow,skin,0,0,0,1,1,1.06,garment([[.034,-.275],[.046,-.2],[.061,-.094],[.058,-.04],[.05,0],[0,.037]],0));
    band(elbow,trim,-.19,.061,.108);
    for(const y of [-.14,-.24])band(elbow,gold,y,.064,.018);
    shape(elbow,skin,0,-.291,.012,.048,.061,.054);
    for(let finger=0;finger<4;finger++)
      shape(elbow,skin,-s*.008,-.342,finger*.024-.027,.038,.03,.014);
    shape(elbow,skin,-s*.04,-.29,.048,.021,.047,.026);
    const leg=joint(hips,s*.112,0);
    shape(leg,prince?trim:cloth,0,0,0,1,1,1.18,garment([
      [0,-.431],[.086,-.421],[.101,-.37],[.119,-.34],[.126,-.246],[.116,-.14],[.102,0],[0,.039]
    ],12));
    band(leg,prince?gold:trim,-.391,.106,.04,.12);
    const knee=joint(leg,0,-.442);
    shape(knee,skin,0,-.183,0,.077,.239,.082);
    if(prince){
      shape(knee,trim,0,0,0,1,1,1.15,garment([[.063,-.32],[.099,-.28],[.124,-.17],[.125,-.06],[.103,.07]],14));
      band(knee,gold,-.314,.078,.023,.09);
    }else{
      band(knee,"#55322b",-.305,.084,.221,.087);
      band(knee,gold,-.206,.087,.026,.09);
    }
    const foot=joint(knee,0,-.437);
    shape(foot,prince?skin:"#412824",0,0,.056,.079,.068,.147);
    if(prince)shape(foot,"#7a3d1e",0,.024,.096,.082,.043,.041);
    shape(foot,"#231b19",0,-.044,.057,.083,.027,.154);
    return {s,arm,elbow,leg,knee,foot};
  });
  const equip=hero?regalia(chest):null;
  let phase=0, pace=0,guard=0,time=0,bow=0,reach=0,raised=0,pull=0;
  function animate(m:Motion,dt:number){
    time+=dt;
    contact.visible=!m.air;
    const blend=1-Math.exp(-14*dt);
    const state=useGameStore.getState();
    const drawing=m.draw>0&&(m.archer||state.weapon==="Bow");
    const hold=drawing||m.follow>0;
    raised=THREE.MathUtils.damp(raised,hold?1:0,hold?12:6,dt);
    pull=THREE.MathUtils.damp(pull,drawing?THREE.MathUtils.smoothstep(m.draw,.13,.95):Number(m.follow>0),14,dt);
    m.follow=Math.max(0,m.follow-dt);
    const scene=state.line>=0?currentBeat(state.chapter,state.storyStep,state.decisions):null;
    const act=scene?.act;
    const speaker=state.line===1&&scene?.reply?.includes(": ")?scene.reply.split(": ")[0]:scene?.speaker;
    const speaking=role==="king"?speaker==="Dasharatha"||speaker==="Janaka":
      role==="sage"?speaker==="Vishwamitra":role==="brother"?speaker==="Lakshmana":false;
    const player=hero||vanara;
    bow+=(Number(player&&(act==="offer"||act==="light"||act==="take"))-bow)*blend;
    reach+=((player?Number(act==="take"||act==="light"):speaking?.36+.15*Math.sin(time*3):0)-reach)*blend;
    monkeyTail.rotation.y=.28*Math.sin(time*2)+pace*.31;
    pace+=(m.speed-pace)*blend;
    guard+=(Number(m.guard)-guard)*blend;
    phase+=dt*(8+4*pace);
    const breath=Math.sin(time*2.4);
    const progress=(remaining:number,duration:number)=>Math.sin(Math.PI*Math.min(1,remaining/duration));
    const dodge=progress(m.dodge,.6),hurt=progress(m.hit,.38),heal=progress(m.heal,1);
    const strike=progress(m.strike,m.heavy?.78:.46);
    const weight=Math.abs(pace);
    hips.position.y=.934-.044*weight*Math.abs(Math.sin(phase))-.21*dodge-.05*guard;
    chest.position.y=.08+.005*breath;
    hips.rotation.z=.036*Math.sin(phase)*weight+.36*dodge;
    chest.rotation.x=.115*weight+.49*dodge-.32*hurt+.26*strike+.63*bow;
    chest.rotation.y=THREE.MathUtils.lerp(.13*Math.sin(phase)*pace+.62*m.side*strike,1.05,raised);
    head.rotation.y=.13*Math.sin(time*1.35)*(1-raised)-chest.rotation.y*(.6+.38*raised);
    head.rotation.x=-.06+.035*breath+.18*heal+.22*bow+(act==="talk"?.058*Math.sin(time*6):0);
    const blink=Math.min(1,Math.abs((time%4.37)-3.6)*11);
    for(const eye of eyes)eye.scale.y=.06+.94*blink;
    tail.rotation.x=.27+weight*.42+.09*Math.sin(time*5);
    const toChest=chest.quaternion.clone().invert();
    const pitch=new THREE.Quaternion().setFromAxisAngle(new THREE.Vector3(1,0,0),m.aimPitch);
    for(const {s,arm,elbow,leg,knee,foot} of limbs){
      const step=s*Math.sin(phase)*pace;
      const punch=m.side===s?strike:0;
      const wave=elder&&speaking&&s===1?.22+.2*Math.sin(time*1.6):0;
      leg.rotation.x=m.air?(s===1?-1.1:.25):step*.56-.16-.62*dodge-.25*guard;
      leg.rotation.z=s*(.085+.13*guard);
      knee.rotation.x=.28+Math.max(0,s*Math.cos(phase))*weight*.76+1.05*dodge+.44*guard+(m.air?.7:0);
      foot.rotation.x=-leg.rotation.x-knee.rotation.x;
      arm.rotation.z=s*(.16+.04*breath+.36*dodge+(m.air?.52:0)+wave*.6);
      arm.rotation.x=-step*.48+.12-.73*guard-.88*heal-.72*wave-.32*hurt;
      elbow.rotation.x=-.36-.45*weight-1.44*guard-1.36*heal-1.5*wave;
      if(s===-1){arm.rotation.x-=reach*1.12;elbow.rotation.x-=reach*(.38+.2*Math.sin(time*4));}
      if(act==="offer"){arm.rotation.x-=bow*.65;elbow.rotation.x-=bow*1.72;arm.rotation.z-=s*bow*.56;}
      arm.rotation.x=THREE.MathUtils.lerp(arm.rotation.x,m.heavy?-2.2:-1.48,punch);
      elbow.rotation.x=THREE.MathUtils.lerp(elbow.rotation.x,-.12,punch);
      if(raised>.001){
        const right=s===-1;
        const hand=new THREE.Vector3(-.125,right?0:.066,right?.796:.47-.37*pull);
        if(!right&&m.follow>0)hand.x+=.16;
        hand.applyQuaternion(pitch).add(new THREE.Vector3(0,.45,0)).applyQuaternion(toChest);
        const hint=new THREE.Vector3(right?-.6:1,right?-1:.04,right?0:-1).applyQuaternion(toChest);
        reachHand(arm,elbow,hand,hint,raised);
      }
    }
    equip?.(limbs[1].elbow,limbs[0].elbow,m.archer||state.weapon==="Bow",raised,m.archer||state.line<0&&!state.storyFinished,m.guard,drawing,m.tip,toChest.multiply(pitch));
    for(const key of ["strike","dodge","hit","heal"] as const)m[key]=Math.max(0,m[key]-dt);
  }
  return {root,animate};
}

export function Human({role,state}:{role:Role;state?:{current:Motion}}){
  const fabric=useTexture("/assets/fabric_pattern_07_nor_gl.jpg");
  const rig=useMemo(()=>{
    const weave=fabric.clone();
    weave.wrapS=weave.wrapT=THREE.RepeatWrapping;
    weave.repeat.set(2,1);
    return makeRig(role,weave);
  },[role,fabric]);
  useEffect(()=>()=>{
    const materials=new Set<THREE.Material>();
    const shapes=new Set<THREE.BufferGeometry>();
    rig.root.traverse(child=>{
      if(child instanceof THREE.Mesh||child instanceof THREE.Line){
        shapes.add(child.geometry);
        for(const material of [child.material].flat())materials.add(material);
      }
    });
    shapes.forEach(g=>g.dispose());
    materials.forEach(m=>{if(m instanceof THREE.MeshStandardMaterial)m.normalMap?.dispose();m.dispose()});
  },[rig]);
  const idle=useMemo(()=>motion(),[]);
  useFrame((_,dt)=>{
    if(!useGameStore.getState().menuOpen)rig.animate(state?.current??idle,Math.min(dt,.08));
  });
  return <primitive object={rig.root}/>;
}
