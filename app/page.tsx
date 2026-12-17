"use client";

import "./moon.css";
import Image from "next/image";
import { useRouter } from "next/navigation";
import { useCallback, useEffect, useRef, useState } from "react";
import { chapters } from "@/content/chapters";
import { savedChapter, useGameStore } from "@/game/store";

type StartupPanel = "none" | "chapters" | "settings" | "controls" | "credits";

export default function Home() {
  const router = useRouter();
  const store = useGameStore();
  const [stage, setStage] = useState<"title" | "menu">("title");
  const score=useRef<HTMLAudioElement>(null);
  const [slots,setSlots]=useState({story:0,manual:0});
  const [message,setMessage]=useState("");
  const [panel, setPanel] = useState<StartupPanel>("none");

  const enter=useCallback(()=>{
    setSlots({story:savedChapter("project-dharma-story"),manual:savedChapter("project-dharma-save")});
    setMessage("");
    setStage("menu");
    void score.current?.play().catch(()=>setMessage("Music could not start."));
  },[]);
  useEffect(()=>{
    if(score.current)score.current.volume=store.masterVolume*store.musicVolume/10000;
  },[store.masterVolume,store.musicVolume]);

  useEffect(() => {
    const onKeyDown = (event: KeyboardEvent) => {
      if(event.repeat||event.target instanceof HTMLButtonElement&&event.code==="Enter")return;
      if(event.code==="Escape"&&stage==="menu"){
        if(panel!=="none")setPanel("none");
        else {score.current?.pause();setStage("title");}
        return;
      }
      if (event.code !== "Enter") return;
      if (stage === "title") {
        event.preventDefault();
        enter();
      }
    };
    window.addEventListener("keydown", onKeyDown);
    return () => window.removeEventListener("keydown", onKeyDown);
  }, [stage,panel,enter]);

  const beginCampaign = () => {
    store.reset();
    useGameStore.setState({graphicsPreset:store.graphicsPreset,masterVolume:store.masterVolume,
      musicVolume:store.musicVolume,sfxVolume:store.sfxVolume});
    router.push("/play?enter=1");
  };

  const continueCampaign = (manual:boolean) => {
    if(!(manual?store.load():store.resumeStory())){
      setMessage("This save is unavailable. Your current journey is unchanged.");
      return;
    }
    router.push("/play?enter=1");
  };

  const selectChapter = (chapter: number) => {
    if(slots.story||slots.manual){
      const restored=slots.story>=slots.manual?store.resumeStory():store.load();
      if(!restored){setMessage("Unable to restore chapter progress.");setPanel("none");return;}
    }
    store.setChapter(chapter);
    setPanel("none");
    router.push("/play?enter=1");
  };

  return (
    <main className={`startup startup--${stage}`}>
      <audio ref={score} src="/assets/sarayu-at-dawn.wav" loop preload="none"/>
          <Image
            className="startup-art"
            src="/assets/moonrise.webp"
            alt="Rama overlooking the lamps of Ayodhya by moonlight"
            width={1365}
            height={768}
            priority
            unoptimized
          />
          <div className="startup-vignette" />
          <div className="fireflies" aria-hidden>{Array.from({length:32},(_,i)=><i key={i} style={{left:(i*37%100)+"%",animationDelay:-(i*1.37)+"s",animationDuration:8+i%9+"s"}}/>)}</div>
          {stage === "title" && (
            <section className="startup-title" aria-label="Game title screen">
              <div className="moon-sigil" aria-hidden>☼</div>
              <h1 aria-label="PROJECT DHARMA THE RAMAYANA"><span>PROJECT DHARMA</span><em>THE</em>RAMAYANA</h1>
              <div className="gold-rule" aria-hidden>✧</div>
              <button className="moon-cta" onClick={()=>router.push("/night")}>Night of Arrows <b>→</b></button>
              <button className="moon-story" onClick={()=>store.resumeStory()?router.push("/play?enter=1"):beginCampaign()}>Play the story</button>
              <button className="moon-menu" aria-label="ENTER GAME" onClick={enter}>Campaign menu</button>
            </section>
          )}

      {stage === "menu" && (
        <section className="startup-menu" aria-label="Main menu">
          <div className="menu-brand">
            <span>PROJECT DHARMA</span>
            <strong>RAMAYANA</strong>
            <small>THE JOURNEY OF RAMA</small>
          </div>
          {panel === "none" && (
            <nav className="startup-menu-options" aria-label="Main menu options">
              <button type="button" onClick={beginCampaign}>New Game</button>
              <button type="button" disabled={!slots.story} onClick={()=>continueCampaign(false)}>Continue</button>
              <button type="button" disabled={!slots.manual} onClick={()=>continueCampaign(true)}>Load Game</button>
              <button type="button" onClick={() => setPanel("chapters")}>Chapter Selection</button>
              <button type="button" onClick={() => setPanel("settings")}>Settings</button>
              <button type="button" onClick={() => setPanel("controls")}>Controls</button>
              <button type="button" onClick={() => setPanel("credits")}>Credits</button>
              <button type="button" onClick={() => {score.current?.pause();setStage("title");}}>Exit Game</button>
              {message&&<p role="status">{message}</p>}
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
                  const unlocked = index + 1 <= Math.max(slots.story,slots.manual,store.chapter);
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
                        <small>{chapter.region}</small>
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
              <button className="panel-action" type="button" onClick={()=>store.setAudioVolume("music",store.musicVolume?0:55)}>
                {store.musicVolume?"Mute music":"Enable music"}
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
                <div><dt>Right Mouse</dt><dd>Heavy strike</dd></div>
                <div><dt>L / B</dt><dd>Target lock / switch equipment</dd></div>
                <div><dt>Shift</dt><dd>Sprint</dd></div>
                <div><dt>Q</dt><dd>Dodge</dd></div>
                <div><dt>F</dt><dd>Block or parry</dd></div>
                <div><dt>Space</dt><dd>Jump</dd></div>
                <div><dt>R</dt><dd>Heal</dd></div>
                <div><dt>E</dt><dd>Interact</dd></div>
                <div><dt>G</dt><dd>Follow the story path</dd></div>
                <div><dt>C</dt><dd>Switch camera</dd></div>
                <div><dt>1–2</dt><dd>Choose dialogue</dd></div>
                <div><dt>Esc</dt><dd>Pause menu</dd></div>
              </dl>
              <button className="panel-back" type="button" onClick={() => setPanel("none")}>Back</button>
            </div>
          )}

          {panel === "credits" && (
            <div className="startup-panel">
              <div className="panel-heading"><p>THE RAMAYANA</p><h2>Credits</h2></div>
              <p className="panel-copy">An adaptation of the Ramayana. Details vary across traditions. Original music includes Sarayu at Dawn.</p>
              <p className="panel-copy">Campaign key art supplied by the project owner. Original asset provenance and licensing remain to be verified before commercial release.</p>
              <button className="panel-back" type="button" onClick={() => setPanel("none")}>Back</button>
            </div>
          )}
        </section>
      )}
    </main>
  );
}
