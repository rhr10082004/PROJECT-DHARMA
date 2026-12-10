export type Quest = {
  id:string; title:string; description:string; region:string; type:"main"|"side"|"exploration"|"character";
  prerequisites:string[]; objectives:string[]; reward:string;
};

export const quests:Quest[]=[
  {id:"awakening-1",title:"A Voice Beneath the Trees",description:"Reach the hermitage and learn why the forest beacon awakened.",region:"Sravana Forest",type:"main",prerequisites:[],objectives:["Follow the amber beacon","Defeat the Ashfang Scout","Speak with the hermit"],reward:"120 XP, Wayfarer's Step"},
  {id:"emberwood-1",title:"The Sage's Last Petition",description:"Carry Varada's warning through the Emberwood.",region:"The Emberwood",type:"side",prerequisites:["awakening-1"],objectives:["Meet Sage Varada","Discover the fallen tablet","Choose whether to protect the shrine"],reward:"Moonthread charm"},
  {id:"vanara-1",title:"The Captains' Trial",description:"Earn passage to Suncrest by completing three frontier trials.",region:"Suncrest Highlands",type:"character",prerequisites:["emberwood-1"],objectives:["Win the forest trial","Earn Soma's trust","Defeat Stoneback Captain"],reward:"Sunsteel upgrade"},
  {id:"lanka-1",title:"Below the Ember Citadel",description:"Find the secret witness beneath Lanka's outer gate.",region:"Lanka of Embers",type:"main",prerequisites:["vanara-1"],objectives:["Cross the citadel","Break the Ember Elite guard","Recover the hidden record"],reward:"Ash Bow"},
  {id:"dharma-1",title:"The Last Witness",description:"Confront the shadow army and choose the ending remembered by the realm.",region:"The Dharma Battlefield",type:"main",prerequisites:["lanka-1"],objectives:["Reach the battlefield","Break the first siege","Defeat Suryakara","Make the final choice"],reward:"Story ending"},
];
