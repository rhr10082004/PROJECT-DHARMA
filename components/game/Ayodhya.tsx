import { Sky, useTexture } from "@react-three/drei";
import { useMemo } from "react";
import * as THREE from "three";

const pillaredBays = [-10, -7, -4, 4, 7, 10];
const sandstone = "#9c7250";
const trim = "#c39869";

function StoneBlock({ position, size, color = sandstone }: {
  position: [number, number, number];
  size: [number, number, number];
  color?: string;
}) {
  return <mesh castShadow receiveShadow position={position}>
    <boxGeometry args={size} />
    <meshStandardMaterial color={color} roughness={.88} />
  </mesh>;
}

function Pillar({ x }: { x: number }) {
  return <group position={[x, 0, -15]}>
    <StoneBlock position={[0, .22, 0]} size={[1.38, .44, 1.38]} color={trim} />
    <StoneBlock position={[0, .59, 0]} size={[1.06, .3, 1.06]} />
    <mesh castShadow receiveShadow position={[0, 2.33, 0]}>
      <cylinderGeometry args={[.36, .52, 3.2, 12]} />
      <meshStandardMaterial color={sandstone} roughness={.9} />
    </mesh>
    <StoneBlock position={[0, 4.06, 0]} size={[.98, .42, 1.02]} color={trim} />
    <StoneBlock position={[0, 4.41, 0]} size={[1.4, .28, 1.37]} />
  </group>;
}

function Pavilion({ position, scale = 1 }: {
  position: [number, number, number];
  scale?: number;
}) {
  return <group position={position} scale={scale}>
    <StoneBlock position={[0, .38, 0]} size={[8, .76, 6.4]} />
    <StoneBlock position={[0, 2.4, -.5]} size={[6.8, 3.5, 4.5]} />
    {[0, 1, 2, 3, 4, 5].map((tier) => (
      <StoneBlock key={tier} position={[0, 4.25 + tier * .58, -.5]}
        size={[7.25 - tier * .91, .6, 4.9 - tier * .62]} color={tier % 2 ? sandstone : trim} />
    ))}
    <mesh castShadow position={[0, 7.7, -.5]}>
      <cylinderGeometry args={[.11, .25, .7, 8]} />
      <meshStandardMaterial color="#c58b3c" metalness={.42} roughness={.46} />
    </mesh>
  </group>;
}

export default function Ayodhya() {
  const texture = useTexture("/assets/dharma/sandstone.webp");

  const paving = useMemo(() => {
    texture.colorSpace = THREE.SRGBColorSpace;
    texture.wrapS = texture.wrapT = THREE.RepeatWrapping;
    texture.repeat.set(12, 14);
    texture.anisotropy = 8;
    texture.needsUpdate = true;
    return texture;
  }, [texture]);

  return <>
    <Sky distance={180} sunPosition={[36, 12, -44]} turbidity={3.4}
      rayleigh={1.65} mieCoefficient={.008} mieDirectionalG={.83} />
    <fog attach="fog" args={["#c8a486", 28, 98]} />
    <hemisphereLight args={["#c3d4ef", "#917050", 1.34]} />
    <directionalLight castShadow position={[18, 12, -15]} color="#ffcea2" intensity={3.2}
      shadow-bias={-.00025} shadow-normalBias={.035} shadow-mapSize-width={2048}
      shadow-mapSize-height={2048} shadow-camera-left={-26} shadow-camera-right={26}
      shadow-camera-top={23} shadow-camera-bottom={-23} />
    <mesh receiveShadow rotation={[-Math.PI / 2, 0, 0]} position={[0, -.02, 0]}>
      <planeGeometry args={[68, 68]} />
      <meshStandardMaterial map={paving} color="#e3cbc0" roughness={.86} />
    </mesh>
    {pillaredBays.map(x => <Pillar key={x} x={x} />)}
    {[-7, 7].map(x => <group key={x} position={[x, 0, -15]}>
      <StoneBlock position={[0, 4.85, 0]} size={[8.3, .42, 1.9]} color={trim} />
      <StoneBlock position={[0, 5.21, 0]} size={[8.8, .3, 2.27]} />
      <StoneBlock position={[0, 3.05, .77]} size={[.76, 2.4, .035]} color="#913829" />
      <StoneBlock position={[0, 1.9, .79]} size={[.79, .12, .045]} color="#b78548" />
    </group>)}
    <Pavilion position={[0, 0, -26]} scale={1.6} />
    <Pavilion position={[-15, 0, -25]} scale={1.06} />
    <Pavilion position={[16, 0, -27]} scale={1.2} />
    <Pavilion position={[-27, 0, -32]} scale={1.4} />
    <Pavilion position={[28, 0, -35]} scale={1.45} />
  </>;
}
