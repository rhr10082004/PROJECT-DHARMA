"use client";
import dynamic from "next/dynamic";

const Game = dynamic(() => import("@/components/game/Game"), {
  ssr: false,
  loading: () => (
    <main className="game-loading" aria-live="polite">
      <p className="eyebrow">Preparing the path</p>
      <h1>THE <span>RAMAYANA</span></h1>
      <p>Loading the world…</p>
    </main>
  ),
});

export default function PlayPage(){ return <Game />; }
