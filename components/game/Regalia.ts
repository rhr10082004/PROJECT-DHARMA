import {useGameStore} from "@/game/store";
import * as THREE from "three";

function ornament(parent:THREE.Object3D, geometry:THREE.BufferGeometry, color:string,x=0,y=0,z=0,metal=.2){
  const mesh=new THREE.Mesh(geometry,new THREE.MeshStandardMaterial({color,metalness:metal,roughness:.4}));
  mesh.position.set(x,y,z);mesh.castShadow=true;parent.add(mesh);
  return mesh;
}

export function arrowModel(){
  const arrow=new THREE.Group();
  ornament(arrow,new THREE.CylinderGeometry(.012,.012,.79,8),"#e4ac55",0,0,.39).rotation.x=Math.PI/2;
  ornament(arrow,new THREE.OctahedronGeometry(.047),"#ffdf85",0,0,.8,.7).scale.z=2;
  for(const angle of [0,Math.PI/2]){
    const vane=ornament(arrow,new THREE.SphereGeometry(1,8,6),"#b7351a",0,0,.085);
    vane.scale.set(.009,.043,.094);vane.rotation.z=angle;
  }
  return arrow;
}

export function regalia(chest:THREE.Group){
  const gold="#f7b547";
  const bow=new THREE.Group(),quiver=new THREE.Group(),blade=new THREE.Group(),shield=new THREE.Group();
  chest.add(bow,quiver,blade,shield);
  quiver.position.set(.04,.22,-.22);
  quiver.rotation.z=-.58;
  ornament(quiver,new THREE.CylinderGeometry(.091,.065,.56,16),"#603424");
  for(const y of [-.25,.21,.27])ornament(quiver,new THREE.CylinderGeometry(.095,.095,.024,16),gold,0,y,0,.7);
  for(let i=-2;i<=2;i++){
    const arrow=arrowModel();
    arrow.scale.setScalar(.84);
    arrow.position.set(i*.047,.55-.018*Math.abs(i),.02*(i%2));
    arrow.rotation.set(Math.PI/2,0,-i*.061);
    quiver.add(arrow);
  }
  const arc=new THREE.CatmullRomCurve3([[-.85,-.165],[-.73,-.22],[-.49,-.073],[-.24,.037],[0,0],[.24,.037],[.49,-.073],[.73,-.22],[.85,-.165]].map(([y,z])=>new THREE.Vector3(0,y,z)));
  const limb=ornament(bow,new THREE.TubeGeometry(arc,42,.027,9,false),"#783612");
  for(const s of [-1,1]){
    ornament(bow,new THREE.TubeGeometry(new THREE.CatmullRomCurve3([0,.05,.1,.15,.2].map(t=>arc.getPoint(s===1?1-t:t))),14,.03,8,false),gold,0,0,0,.7);
    ornament(bow,new THREE.CylinderGeometry(.038,.038,.047,10),gold,0,s*.12,.014,.7);
  }
  const cord=new THREE.Line(new THREE.BufferGeometry().setFromPoints([
    new THREE.Vector3(0,-.85,-.165),new THREE.Vector3(0,0,-.165),new THREE.Vector3(0,.85,-.165)
  ]),new THREE.LineBasicMaterial({color:"#fff0c5"}));
  bow.add(cord);
  const arrow=arrowModel();bow.add(arrow);
  ornament(blade,new THREE.OctahedronGeometry(1),"#ccdfec",0,0,.41,.72).scale.set(.014,.065,.47);
  ornament(blade,new THREE.CylinderGeometry(.028,.028,.27,10),gold,0,0,.04,.75);
  ornament(blade,new THREE.SphereGeometry(.044,10,8),gold,0,0,-.14,.7);
  ornament(shield,new THREE.SphereGeometry(1,24,16),"#71341c").scale.set(.255,.255,.062);
  ornament(shield,new THREE.TorusGeometry(.25,.016,8,28),gold,0,0,0,.7);
  ornament(shield,new THREE.SphereGeometry(.064,14,10),gold,0,0,.065,.7);

  const hand=new THREE.Vector3(),other=new THREE.Vector3();
  return (left:THREE.Group,right:THREE.Group,archer:boolean,raised:number,carrying:boolean,blocking:boolean,drawing:boolean,tip:THREE.Vector3,orientation:THREE.Quaternion)=>{
    const finish=useGameStore.getState().travel.finish;
    limb.material.color.set(finish==="Jade"?"#16ca98":finish==="Sun gold"?"#ffcc37":"#783612");
    bow.visible=carrying&&archer;blade.visible=shield.visible=carrying&&!archer;
    if(!carrying)return;
    chest.updateWorldMatrix(true,false);
    chest.worldToLocal(left.localToWorld(hand.set(0,-.31,.015)));
    chest.worldToLocal(right.localToWorld(other.set(0,-.31,.015)));
    if(!archer){
      blade.position.copy(other);
      blade.rotation.x=-.45+right.rotation.x*.35;
      shield.position.copy(hand);shield.position.z+=.11;
      shield.rotation.y=blocking?.2:1.1;
      return;
    }
    // Local -X is Rama's right side when he faces +Z.
    bow.position.copy(other);
    bow.rotation.set(1.23,0,-.16);
    bow.quaternion.slerp(orientation,raised);
    arrow.visible=drawing&&raised>.44;
    if(arrow.visible){
      bow.worldToLocal(chest.localToWorld(hand));
      other.copy(hand);
      arrow.position.copy(other);
      arrow.quaternion.setFromUnitVectors(new THREE.Vector3(0,0,1),new THREE.Vector3(0,.066,0).sub(other).normalize());
      arrow.localToWorld(tip.set(0,0,.8));
    }else{
      other.set(0,0,-.165);
      bow.localToWorld(tip.set(0,0,.1));
    }
    cord.geometry.attributes.position.setXYZ(1,other.x,other.y,other.z);
    cord.geometry.attributes.position.needsUpdate=true;
  };
}
