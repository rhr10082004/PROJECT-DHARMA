"use client";

import Image from "next/image";
import { useRouter } from "next/navigation";
import { useEffect, useState } from "react";
import { chapters } from "@/content/chapters";
import { useGameStore } from "@/game/store";

type StartupPanel = "none" | "chapters" | "settings" | "controls" | "credits";

export default function Home() {
  const router = useRouter();
  const store = useGameStore();
  const [stage, setStage] = useState<"studio" | "title" | "menu">("studio");
  const [panel, setPanel] = useState<StartupPanel>("none");

  useEffect(() => {
    const timer = window.setTimeout(() => setStage("title"), 1800);
    return () => window.clearTimeout(timer);
  }, []);

  useEffect(() => {
    const onKeyDown = (event: KeyboardEvent) => {
      if (event.code !== "Enter") return;
      if (stage === "title") {
        event.preventDefault();
        setStage("menu");
      }
    };
    window.addEventListener("keydown", onKeyDown);
    return () => window.removeEventListener("keydown", onKeyDown);
  }, [stage]);

  const beginCampaign = () => {
    store.reset();
    router.push("/play");
  };

  const continueCampaign = () => {
    store.load();
    router.push("/play");
  };

  const selectChapter = (chapter: number) => {
    store.setChapter(chapter);
    setPanel("none");
    router.push("/play");
  };

  return (
    <main className={`startup startup--${stage}`}>
      {stage === "studio" && (
        <div className="studio-intro" aria-label="The Ramayana studio introduction">
          <span>MYTHOLOGICAL ADVENTURE STUDIO</span>
          <strong>THE RAMAYANA</strong>
        </div>
      )}

      {stage !== "studio" && (
        <>
          <Image
            className="startup-art"
            src="/assets/project-dharma-key-art.png"
            alt="Rama, Sita, Lakshmana, and Hanuman in a mythic Ramayana landscape"
            width={1365}
            height={768}
            priority
            unoptimized
          />
          <div className="startup-vignette" />
          {stage === "title" && (
            <section className="startup-title" aria-label="Game title screen">
              <p>THE JOURNEY OF RAMA</p>
              <h1><span>THE</span> RAMAYANA</h1>
              <button type="button" onClick={() => setStage("menu")}>ENTER GAME</button>
              <small>PRESS ENTER TO BEGIN</small>
            </section>
          )}
        </>
      )}

      {stage === "menu" && (
        <section className="startup-menu" aria-label="Main menu">
          <div className="menu-brand">
            <span>THE</span>
            <strong>RAMAYANA</strong>
            <small>THE JOURNEY OF RAMA</small>
          </div>
          {panel === "none" && (
            <nav className="startup-menu-options" aria-label="Main menu options">
              <button type="button" onClick={beginCampaign}>New Game</button>
              <button type="button" onClick={continueCampaign}>Continue</button>
              <button type="button" onClick={continueCampaign}>Load Game</button>
              <button type="button" onClick={() => setPanel("chapters")}>Chapter Selection</button>
              <button type="button" onClick={() => setPanel("settings")}>Settings</button>
              <button type="button" onClick={() => setPanel("controls")}>Controls</button>
              <button type="button" onClick={() => setPanel("credits")}>Credits</button>
              <button type="button" onClick={() => setStage("title")}>Exit Game</button>
            </nav>
          )}

          {panel === "chapters" && (
            <div className="startup-panel chapter-selection">
              <div className="panel-heading">
                <p>Campaign Progress</p>
                <h2>Chapter Selection</h2>
              </div>
              <div className="chapter-list">
                {chapters.map((chapter, index) => {
                  const unlocked = index + 1 <= store.chapter;
                  return (
                    <button
                      type="button"
                      key={chapter.name}
                      disabled={!unlocked}
                      onClick={() => selectChapter(index + 1)}
                    >
                      <span>{String(index + 1).padStart(2, "0")}</span>
                      <div>
                        <strong>{chapter.name}</strong>
                        <small>{chapter.region} · {chapter.targetDuration}</small>
                      </div>
                      <em>{unlocked ? "ENTER" : "LOCKED"}</em>
                    </button>
                  );
                })}
              </div>
              <button className="panel-back" type="button" onClick={() => setPanel("none")}>Back</button>
            </div>
          )}

          {panel === "settings" && (
            <div className="startup-panel">
              <div className="panel-heading"><p>Display and Audio</p><h2>Settings</h2></div>
              {(["Low", "Medium", "High", "Ultra"] as const).map((preset) => (
                <button
                  type="button"
                  className="panel-action"
                  key={preset}
                  onClick={() => store.setGraphicsPreset(preset)}
                >
                  Graphics: {preset}{store.graphicsPreset === preset ? " — Active" : ""}
                </button>
              ))}
              <button className="panel-action" type="button" onClick={() => store.setAudioVolume("master", store.masterVolume >= 100 ? 80 : 100)}>
                Master Audio — {store.masterVolume}%
              </button>
              <button className="panel-back" type="button" onClick={() => setPanel("none")}>Back</button>
            </div>
          )}

          {panel === "controls" && (
            <div className="startup-panel controls-panel">
              <div className="panel-heading"><p>Keyboard and Mouse</p><h2>Controls</h2></div>
              <dl>
                <div><dt>W A S D</dt><dd>Move</dd></div>
                <div><dt>Mouse</dt><dd>Camera and aim</dd></div>
                <div><dt>Left Mouse</dt><dd>Attack or fire arrow</dd></div>
                <div><dt>Right Mouse</dt><dd>Aim bow or secondary attack</dd></div>
                <div><dt>Middle Mouse</dt><dd>Target lock</dd></div>
                <div><dt>Shift</dt><dd>Sprint</dd></div>
                <div><dt>Ctrl</dt><dd>Dodge</dd></div>
                <div><dt>Alt</dt><dd>Block or parry</dd></div>
                <div><dt>Space</dt><dd>Jump</dd></div>
                <div><dt>R</dt><dd>Nock arrow or prepare weapon</dd></div>
                <div><dt>E</dt><dd>Interact</dd></div>
                <div><dt>Q</dt><dd>Special ability</dd></div>
                <div><dt>H</dt><dd>Heal</dd></div>
                <div><dt>1–4</dt><dd>Divine weapons or abilities</dd></div>
                <div><dt>Esc</dt><dd>Pause menu</dd></div>
              </dl>
              <button className="panel-back" type="button" onClick={() => setPanel("none")}>Back</button>
            </div>
          )}

          {panel === "credits" && (
            <div className="startup-panel">
              <div className="panel-heading"><p>THE RAMAYANA</p><h2>Credits</h2></div>
              <p className="panel-copy">Development and source implementation: The Ramayana project team.</p>
              <p className="panel-copy">Campaign key art supplied by the project owner. Original asset provenance and licensing remain to be verified before commercial release.</p>
              <button className="panel-back" type="button" onClick={() => setPanel("none")}>Back</button>
            </div>
          )}
        </section>
      )}
    </main>
  );
}
