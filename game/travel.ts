import {z} from "zod";
import {chapterLand, lands} from "./lands";

export const regions=[
 ["Madhava","Malini","Palace seal","Jasmine comb","Copper lamp","Lotus bead","Seal of the court","Flowers for the river"],
 ["Atreya","Vana","Bark scroll","Rain flute","River stone","Sal pendant","Letters for the hermitage","Call of the thrush"],
 ["Gautama","Padma","Clay cup","Reed basket","Ochre spindle","Peacock clasp","Water for the travellers","Basket of the weaver"],
 ["Tara","Angada","Sun disc","Scout’s anklet","Honey pot","Hill crystal","The mountain watch","A scout returns"],
 ["Nala","Nila","Conch","Mason’s cord","Pearl shell","Coral branch","Signal at low tide","Measure the crossing"],
 ["Trijata","Vibhishana","Ashoka blossom","Ivory tablet","Gold leaf","Sandalwood box","Memories of the garden","Records of Lanka"],
];
export const trials=["Lotus • still","River • moving","Horizon • distant"];
export const marks=[30,40,50];
export const travelSchema=z.object({
  away:z.number().int().min(0).max(5).nullable(),
  home:z.tuple([z.number(),z.number(),z.number()]),
  visited:z.array(z.number().int().min(0).max(5)),
  found:z.array(z.string()),active:z.array(z.string()),done:z.array(z.string()),
  seen:z.array(z.string()),scores:z.array(z.array(z.number())).length(3),
  finish:z.enum(["Teak","Jade","Sun gold"]), shots:z.number(),hits:z.number()
});
export type Travel=z.infer<typeof travelSchema>;
export function fresh():Travel{return {away:null,home:[0,0,8],visited:[0],found:[],active:[],done:[],seen:[],scores:[[],[],[]],finish:"Teak",shots:0,hits:0}}
export const landOf=(s:{chapter:number;travel:Travel})=>s.travel.away??chapterLand(s.chapter);
export const id=(land:number,i:number)=>land+"-"+i;
export const daily=()=>"day-"+new Date().toISOString().slice(0,10);
export type Site={key:string;name:string;x:number;z:number;kind:"guide"|"relic"|"road";slot:number};
const routes=[
 [[-3,6],[4,2],[8,-11],[-9,12],[4,-13],[-4,-2],[0,-15]],
 [[-3,6],[3,-4],[-13,-9],[11,14],[-2,-23],[17,-4],[1,-26]],
 [[-3,6],[3,2],[12,9],[-15,11],[8,-18],[-2,20],[1,-26]],
 [[-3,6],[3,-4],[11,-9],[-12,17],[18,12],[2,23],[1,-26]],
 [[-3,6],[3,2],[3,-13],[-9,17],[-3,23],[3,-5],[0,-24]],
 [[-3,6],[3,2],[9,-12],[-12,16],[12,14],[-3,22],[0,26]]
];
export const sites:Site[][]=routes.map((points,r)=>points.map(([x,z],slot)=>({
 key:id(r,slot),slot,x,z,name:slot===6?(r===5?"Road to Ayodhya":"Road to "+lands[r+1]):regions[r][slot],
 kind:slot===6?"road":slot<2?"guide":"relic"
})));
export const distance=(o:Site,x:number,z:number)=>Math.hypot(x-o.x,z-o.z);
export const near=(r:number,t:Travel,x:number,z:number)=>sites[r].find(o=>!t.found.includes(o.key)&&distance(o,x,z)<2.3);
export function medals(t:Travel,main:number,tutorial:boolean){
 return [
  ["First Journey",+tutorial,1],["Explorer",t.seen.length,10],["Forest Wanderer",+t.visited.includes(1),1],
  ["Master Archer",t.scores.filter((a,i)=>a[0]>=marks[i]).length,3],
  ["Treasure Hunter",t.found.length,20],["Helping Hand",t.done.filter(k=>/^\d-/.test(k)).length,10],
  ["Dharma Seeker",t.done.length+main,25],["Legendary Explorer",t.visited.length,6]
 ] as [string,number,number][];
}
export function interact(t:Travel,r:number,o:Site){
 const key=o.key;
 const person=regions[r];
 if(o.kind==="relic"){
   if(t.found.includes(key))return;
   return {patch:{found:[...t.found,key]},xp:25,text:"Recovered "+o.name};
 }
 if(o.kind!=="guide")return;
 const title=person[o.slot+6],need=person[o.slot+2];
 if(t.done.includes(key))return {patch:{},xp:0,text:o.name+" • You have my gratitude."};
 if(!t.active.includes(key))return {patch:{active:[...t.active,key]},xp:0,text:o.name+" • Find the "+need+" and return to me."};
 if(!t.found.includes(id(r,o.slot+2)))return {patch:{},xp:0,text:o.name+" • Still looking for the "+need+"?"};
 return {patch:{active:t.active.filter(k=>k!==key),done:[...t.done,key]},xp:80,text:title+" complete"};
}
export type Trial={tier:number;elapsed:number;score:number;shots:number;hits:number};
export const target=(tier:number,t:number):[number,number,number]=>[tier===0?0:Math.sin(t*(tier===1?1.16:1.65))*(tier===1?2.1:3),1.42,tier===2?-13:tier===1?-6:0];
export function scoreShot(miss:number){return miss>.86?0:miss<.23?30:miss<.52?20:10}
export function rank(t:Travel,round:Trial){
 const {tier,score}=round, scores=t.scores.map((a,i)=>i===tier?[...a,score].sort((x,y)=>y-x).slice(0,5):a);
 const wins=[...(score>=marks[tier]?["trial-"+tier]:[]),...(round.hits>=3?[daily()]:[])].filter(k=>!t.done.includes(k));
 return {patch:{scores,shots:t.shots+round.shots,hits:t.hits+round.hits,done:[...t.done,...wins]},xp:100*wins.length,text:trials[tier]+" • "+score+" points"};
}
