import { useFrame } from "@react-three/fiber";
import { useMemo, useRef } from "react";
import * as THREE from "three";

type Role = "rama" | "rival" | "mentor";
const palettes = {
  rama: { skin: "#7185a5", cloth: "#c66b18", trim: "#b88b43", hair: "#262025" },
  rival: { skin: "#955b43", cloth: "#632b24", trim: "#966548", hair: "#271d1a" },
  mentor: { skin: "#936148", cloth: "#974a27", trim: "#a67b51", hair: "#77716b" },
};

function Shape({ at, size, color, metalness = 0 }: {
  at: [number, number, number];
  size: [number, number, number];
  color: string;
  metalness?: number;
}) {
  return <mesh castShadow position={at} scale={size}>
    <sphereGeometry args={[1, 18, 12]} />
    <meshStandardMaterial color={color} roughness={metalness ? .46 : .73} metalness={metalness} />
  </mesh>;
}

export default function TrainingCharacter({ role }: { role: Role }) {
  const palette = palettes[role];
  const root = useRef<THREE.Group>(null);
  const body = useRef<THREE.Group>(null);
  const limbs = useRef<(THREE.Group | null)[]>([]);
  const previous = useMemo(() => new THREE.Vector3(), []);
  const position = useMemo(() => new THREE.Vector3(), []);
  const phase = useRef(0);
  const stride = useRef(0);
  const firstFrame = useRef(true);
  const bow = useMemo(() => new THREE.CatmullRomCurve3([
    new THREE.Vector3(-.19, .68, 0), new THREE.Vector3(.01, .48, 0),
    new THREE.Vector3(.13, 0, 0), new THREE.Vector3(.01, -.48, 0),
    new THREE.Vector3(-.19, -.68, 0),
  ]), []);

  useFrame((_, delta) => {
    if (!root.current || !body.current) return;
    root.current.getWorldPosition(position);
    const speed = firstFrame.current ? 0 : Math.hypot(
      position.x - previous.x, position.z - previous.z,
    ) / Math.max(.001, delta);
    firstFrame.current = false;
    previous.copy(position);
    phase.current += delta * (4 + Math.min(speed, 8));
    stride.current = THREE.MathUtils.damp(stride.current, Math.min(speed * .11, .64), 12, delta);
    const swing = Math.sin(phase.current) * stride.current;
    body.current.position.y = Math.abs(swing) * .055 + Math.sin(phase.current * .45) * .008;
    limbs.current.forEach((limb, index) => {
      if (limb) limb.rotation.x = swing * (index % 2 ? -1 : 1) * (index < 2 ? -1 : .8);
    });
  });

  return <group ref={root} rotation={[0, role === "rival" ? 0 : Math.PI, 0]}>
    <group ref={body}>
      <Shape at={[0,1.23,0]} size={[.29,.34,.16]} color={palette.skin} />
      <Shape at={[0,1.3,.048]} size={[.29,.235,.145]} color={palette.trim} metalness={.48} />
      <Shape at={[0,.91,0]} size={[.244,.16,.152]} color={palette.cloth} />
      <Shape at={[0,1.003,0]} size={[.251,.055,.159]} color={palette.trim} metalness={.42} />
      <mesh castShadow position={[.045,.79,.09]} rotation={[.08,0,-.29]}>
        <capsuleGeometry args={[.123,.45,5,14]} />
        <meshStandardMaterial color={palette.cloth} roughness={.9} />
      </mesh>
      <Shape at={[0,1.53,0]} size={[.091,.12,.089]} color={palette.skin} />
      <Shape at={[0,1.736,-.036]} size={[.132,.183,.135]} color={palette.hair} />
      <Shape at={[0,1.696,.025]} size={[.113,.145,.106]} color={palette.skin} />
      <Shape at={[0,1.684,.124]} size={[.023,.043,.023]} color={palette.skin} />
      {[-1,1].map((side, index) => <group key={side}>
        <Shape at={[side*.108,1.698,.027]} size={[.023,.045,.027]} color={palette.skin} />
        <Shape at={[side*.043,1.726,.117]} size={[.021,.009,.006]} color="#342526" />
        <group position={[side*.281,1.417,0]} ref={part=>{limbs.current[index]=part}}>
          <Shape at={[side*.026,-.112,0]} size={[.087,.155,.083]} color={palette.skin} />
          <Shape at={[side*.05,-.335,.008]} size={[.064,.133,.064]} color={palette.skin} />
          <Shape at={[side*.05,-.353,.008]} size={[.071,.041,.07]} color={palette.trim} metalness={.4} />
          <Shape at={[side*.05,-.469,.018]} size={[.058,.076,.044]} color={palette.skin} />
        </group>
        <group position={[side*.118,.88,0]} ref={part=>{limbs.current[index+2]=part}}>
          <Shape at={[0,-.18,0]} size={[.114,.238,.109]} color={palette.cloth} />
          <Shape at={[0,-.558,0]} size={[.066,.215,.066]} color={palette.skin} />
          <Shape at={[0,-.818,.06]} size={[.087,.058,.145]} color="#382c25" />
        </group>
      </group>)}
      {role === "rama" && <>
        <Shape at={[0,1.783,.119]} size={[.012,.026,.014]} color="#e6d8b2" />
        <Shape at={[0,1.914,-.023]} size={[.081,.068,.082]} color={palette.hair} />
        <group position={[.17,1.13,-.2]} rotation={[0,.2,-.53]}>
          <mesh castShadow>
            <tubeGeometry args={[bow, 28, .023, 8, false]} />
            <meshStandardMaterial color="#b68443" metalness={.48} roughness={.43} />
          </mesh>
          <mesh position={[-.19,0,0]}>
            <cylinderGeometry args={[.004,.004,1.36,6]} />
            <meshStandardMaterial color="#d5be91" />
          </mesh>
        </group>
      </>}
    </group>
  </group>;
}
