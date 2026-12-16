import { useEffect } from "react";
import { useGameStore } from "@/game/store";

// Synthesize the forest locally. Browsers require a gesture before audio can start.
export function useSoundscape(){
  useEffect(()=>{
    if(!window.AudioContext)return;
    let ctx:AudioContext|undefined;
    let birds=0,phrase=0,stepDistance=0;
    function start(){
      if(ctx){if(ctx.state==="suspended")void ctx.resume();return;}
      const audio=new AudioContext();
      ctx=audio;
      const master=audio.createGain();
      master.connect(audio.destination);
      const effects=audio.createGain(),ambience=audio.createGain(),music=audio.createGain();
      effects.connect(master);
      ambience.connect(effects);
      music.connect(master);
      const stream=audio.createGain();
      stream.connect(ambience);
      const buffer=audio.createBuffer(1,audio.sampleRate*4,audio.sampleRate);
      const data=buffer.getChannelData(0);
      for(let i=0;i<data.length;i++)data[i]=Math.random()*2-1;
      function noise(frequency:number,destination:AudioNode,loop:boolean){
        const s=audio.createBufferSource(),filter=audio.createBiquadFilter();
        s.buffer=buffer;s.loop=loop;
        filter.type="lowpass";filter.frequency.value=frequency;
        s.connect(filter).connect(destination);
        s.start(0,Math.random()*3);
        return s;
      }
      master.gain.value=0;
      music.gain.value=0;
      effects.gain.value=0;
      stream.gain.value=0;
      noise(2400,stream,true);
      function sync(){
        const state=useGameStore.getState();
        const level=document.hidden||state.menuOpen?0:state.masterVolume/100;
        const calm=state.line>=0?.35:1;
        const now=audio.currentTime;
        master.gain.setTargetAtTime(level,now,.08);
        effects.gain.setTargetAtTime(state.sfxVolume/100,now,.05);
        ambience.gain.setTargetAtTime(calm,now,.25);
        music.gain.setTargetAtTime(calm*state.musicVolume/100,now,.25);
        const near=Math.max(0,1-Math.abs(state.position[0]+18)/9);
        stream.gain.setTargetAtTime(.032*near,now,.45);
      }
      sync();
      const unsub=useGameStore.subscribe((s,p)=>{
        if(s.menuOpen!==p.menuOpen||s.sfxVolume!==p.sfxVolume||s.musicVolume!==p.musicVolume||s.masterVolume!==p.masterVolume||s.position!==p.position||s.line!==p.line)sync();
      });
      document.addEventListener("visibilitychange",sync);
      // Schedule short phrases on the audio clock so slow render frames don't shift notes.
      const melodies=[
        [1,1.125,1.25,1.5,1.25,1.125,1],
        [1.5,1.667,2,1.667,1.5,1.25,1.5],
        [1.25,1.5,1.125,1.25,1.125,1,.75],
      ];
      let verse=0;
      function playPhrase(){
        const now=audio.currentTime+.1;
        const melody=melodies[verse++%melodies.length];
        function note(offset:number,hz:number,duration:number,flute:boolean){
          const t=now+offset;
          const partials=flute?[.032,.004]:[.038,.016,.009,.004];
          partials.forEach((volume,i)=>{
            const tone=audio.createOscillator(),env=audio.createGain();
            const pitch=hz*(i+1);
            tone.frequency.setValueAtTime(pitch*(flute?.984:1.003),t);
            tone.frequency.linearRampToValueAtTime(pitch,t+.14);
            env.gain.setValueAtTime(0,t);
            env.gain.linearRampToValueAtTime(volume,t+(flute?.16:.012));
            if(flute)env.gain.linearRampToValueAtTime(volume*.72,t+duration*.62);
            env.gain.exponentialRampToValueAtTime(.00001,t+duration);
            tone.connect(env).connect(music);
            tone.start(t);tone.stop(t+duration);
          });
        }
        [1,1.5,2,1.5,1,2,1.5,1].forEach((ratio,i)=>note(i*1.85,146.83*ratio,5,false));
        [1.1,2.55,3.28,4.95,7.6,8.5,10.25].forEach((at,i)=>
          note(at,293.66*melody[i],[1.6,.82,1.8,2.5,1,1.85,3.1][i],true));
        phrase=window.setTimeout(playPhrase,16500+Math.random()*3500);
      }
      playPhrase();
      function calls(){
        const f=1750+Math.random()*1100;
        for(let i=0;i<3;i++){
          const time=audio.currentTime+i*.19;
          const osc=audio.createOscillator(),g=audio.createGain();
          osc.frequency.setValueAtTime(f+i*110,time);
          osc.frequency.exponentialRampToValueAtTime(f*(i===1?.74:1.4),time+.106);
          g.gain.setValueAtTime(0,time);
          g.gain.linearRampToValueAtTime(.009,time+.02);
          g.gain.exponentialRampToValueAtTime(.0001,time+.135);
          osc.connect(g).connect(ambience);osc.start(time);osc.stop(time+.15);
        }
        birds=window.setTimeout(calls,8500+Math.random()*11000);
      }
      birds=window.setTimeout(calls,5800);
      function step(event:Event){
        stepDistance+=(event as CustomEvent<number>).detail;
        if(stepDistance<.97)return;
        stepDistance=0;
        const t=audio.currentTime,g=audio.createGain();
        g.connect(effects);
        g.gain.setValueAtTime(.26,t);
        g.gain.exponentialRampToValueAtTime(.001,t+.18);
        noise(650+Math.random()*450,g,false).stop(t+.2);
      }
      window.addEventListener("game:stride",step);
      function cue(event:Event){
        const bell=event.type==="game:bell",now=audio.currentTime;
        for(const pitch of bell?[660,990,1320]:[190,380]){
          const tone=audio.createOscillator(),level=audio.createGain();
          tone.frequency.setValueAtTime(pitch,now);
          if(!bell)tone.frequency.exponentialRampToValueAtTime(74,now+.16);
          level.gain.setValueAtTime(.075,now);
          level.gain.exponentialRampToValueAtTime(.0001,now+(bell?1.5:.24));
          tone.connect(level).connect(effects);tone.start(now);tone.stop(now+(bell?1.6:.28));
        }
      }
      window.addEventListener("game:bell",cue);window.addEventListener("game:twang",cue);
      cleanup=()=>{
        window.removeEventListener("game:bell",cue);window.removeEventListener("game:twang",cue);
        unsub();window.clearTimeout(birds);window.clearTimeout(phrase);
        window.removeEventListener("game:stride",step);
        document.removeEventListener("visibilitychange",sync);
        void audio.close();
      };
    }
    let cleanup=()=>{};
    window.addEventListener("pointerdown",start);
    window.addEventListener("keydown",start);
    return ()=>{
      window.removeEventListener("pointerdown",start);
      window.removeEventListener("keydown",start);
      cleanup();
    };
  },[]);
}
