"use client";
import { create } from "zustand";
export type CameraMode="third"|"first";
interface GameState {
 health:number; stamina:number; xp:number; level:number; enemyHealth:number; bossHealth:number;
 chapter:number; cameraMode:CameraMode; menuOpen:boolean; defeated:number; toast:string; decisions:string[];
 setHealth:(v:number)=>void; setStamina:(v:number)=>void; setEnemyHealth:(v:number)=>void; setBossHealth:(v:number)=>void;
 addXp:(v:number)=>void; setCameraMode:(v:CameraMode)=>void; toggleMenu:()=>void; setToast:(v:string)=>void;
 nextChapter:()=>void; defeatEnemy:()=>void; makeDecision:(v:string)=>void; save:()=>void; load:()=>void; reset:()=>void;
}
export const useGameStore=create<GameState>((set,get)=>({
 health:100,stamina:100,xp:0,level:1,enemyHealth:100,bossHealth:240,chapter:1,cameraMode:"third",menuOpen:false,defeated:0,toast:"",decisions:[],
 setHealth:(health)=>set({health:Math.max(0,Math.min(100,health))}),
 setStamina:(stamina)=>set({stamina:Math.max(0,Math.min(100,stamina))}),
 setEnemyHealth:(enemyHealth)=>set({enemyHealth:Math.max(0,enemyHealth)}),
 setBossHealth:(bossHealth)=>set({bossHealth:Math.max(0,bossHealth)}),
 addXp:(value)=>set(s=>{const xp=s.xp+value;return{xp,level:1+Math.floor(xp/200)};}),
 setCameraMode:(cameraMode)=>set({cameraMode}),toggleMenu:()=>set(s=>({menuOpen:!s.menuOpen})),setToast:(toast)=>set({toast}),
 nextChapter:()=>set(s=>({chapter:Math.min(5,s.chapter+1),toast:"Chapter progress saved"})),
 defeatEnemy:()=>set(s=>({defeated:s.defeated+1,enemyHealth:100,toast:"Enemy defeated"})),
 makeDecision:(value)=>set(s=>({decisions:[...s.decisions,value],toast:"A consequence takes root"})),
 save:()=>{const s=get();localStorage.setItem("project-dharma-save",JSON.stringify({health:s.health,stamina:s.stamina,xp:s.xp,level:s.level,chapter:s.chapter,defeated:s.defeated,decisions:s.decisions}));set({toast:"Journey saved"})},
 load:()=>{const raw=localStorage.getItem("project-dharma-save");if(!raw)return set({toast:"No local save found"});set({...JSON.parse(raw),toast:"Journey restored"})},
 reset:()=>set({health:100,stamina:100,xp:0,level:1,enemyHealth:100,bossHealth:240,chapter:1,cameraMode:"third",menuOpen:false,defeated:0,toast:"",decisions:[]}),
}));
