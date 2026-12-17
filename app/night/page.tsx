"use client";
import dynamic from "next/dynamic";
const Night=dynamic(()=>import("@/components/game/Night"),{ssr:false,loading:()=> <main className="game-loading">Lighting Ayodhya…</main>});
export default function NightPage(){return <Night/>}
