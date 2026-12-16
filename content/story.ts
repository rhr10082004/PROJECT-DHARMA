export type Act = "talk"|"guard"|"fight"|"archery"|"light"|"take"|"jump"|"offer"|"gate";
export type Beat = {
  act:Act; x:number; z:number; title:string; speaker:string; words:string;
  reply?:string; choice?:[string,string];
};
const scene=(act:Act,x:number,z:number,title:string,speaker:string,words:string,reply?:string,choice?:[string,string]):Beat=>
  ({act,x,z,title,speaker,words,reply,choice});

export const story:Beat[][]=[
  [
    scene("talk",0,3,"Speak with Lakshmana","Lakshmana","Rama, Sage Vishwamitra has come to court. He asks for you by name.","Father offered him the whole army. The sage shook his head. Shall we go to them now?",["Take me to Father","Practise together first"]),
    scene("guard",0,0,"Guard Lakshmana’s strike","Lakshmana","Good. You waited. Now try to get past my guard."),
    scene("fight",0,0,"Finish the practice bout","Lakshmana","Enough! You’ve won the bout. Now the lotus trial. Remember the promise you made me?","Rama: If I miss, I carry both our packs."),
    scene("archery",0,-10,"Ring the lotus target","Lakshmana","That bell could wake the whole palace. I suppose I’m carrying my own pack.","Come, brother. Father is waiting."),
    scene("talk",3,-6,"Join Dasharatha and Vishwamitra","Vishwamitra","Rama, each time we begin the sacred rites, our hermitage comes under attack. Will you and Lakshmana walk with me and guard the fire?","Dasharatha: I had hoped to keep you here a little longer, my son. Go with the sage. I will tell your mother.",["Light a lamp for Mother","Leave with Lakshmana"]),
    scene("light",-3,-6,"Light the farewell lamp","Rama","When I was small, she left one burning until I came home. Now it’s my turn."),
    scene("gate",-7,-14,"Leave through the forest gate","Lakshmana","I packed two bedrolls. Don’t ask me to stay behind.","Rama: I was going to ask if you remembered the food.")
  ],
  [
    scene("talk",0,3,"Follow Vishwamitra into the forest","Vishwamitra","Listen, Rama. Even the birds have fallen silent. Tataka walks these woods. Beyond them lies Siddhashrama."),
    scene("fight",0,-2,"Face Tataka in the forest","Vishwamitra","Hear the thrush, Rama? It has been years since I heard its song here. Come, the path to Siddhashrama is open."),
    scene("light",4,-6,"Kindle the fire at Siddhashrama","Lakshmana","I’ll take the first watch, brother. You rest until the moon clears those trees."),
    scene("fight",1,-9,"Defend the sacred fire from Subahu","Vishwamitra","Six days and six nights you stood watch. Look, Rama. The last offering has reached the fire."),
    scene("gate",-7,-14,"Follow the road to Mithila","Vishwamitra","King Janaka has summoned the princes to Mithila. There is someone I want you to meet.")
  ],
  [
    scene("talk",1,2,"Enter Janaka’s court","Janaka","Generations have guarded Shiva’s bow. My daughter Sita has watched a hundred proud men fail to lift it."),
    scene("offer",0,-4,"Bow before the sacred dais","Rama","I asked permission, then lifted the bow. As I bent it, a crack like thunder shook the hall."),
    scene("take",4,-7,"Accept the wedding garland","Sita","Everyone heard the thunder. I saw you turn to see whether I was frightened.","Rama: I was frightened enough for both of us."),
    scene("gate",-7,-14,"Return home together","Sita","Our wedding lamps are still burning. Let’s carry their flame home.")
  ],
  [
    scene("talk",0,3,"Hear the royal decree","Lakshmana","Kaikeyi has called in Father’s promises. Bharata will be king. Your sentence is fourteen years in the forest."),
    scene("offer",-4,-2,"Lay down the crown","Rama","If my word means anything, it must mean something when keeping it hurts."),
    scene("light",4,-7,"Make camp at Panchavati","Sita","Leave a space by the fire. I’ll plant jasmine there. Fourteen years is long enough for a garden.")
  ],
  [
    scene("take",0,2,"Examine the golden tracks","Rama","Gold dust on the leaves. The deer was an illusion. That cry in my voice drew Lakshmana away too."),
    scene("take",5,-4,"Recover Sita’s anklet","Lakshmana","I know this anklet. I saw it every morning when I bowed at her feet."),
    scene("offer",-3,-9,"Give water to Jatayu","Jatayu","I tried to stop his chariot. Ravana took her south. Hurry, sons of Dasharatha.")
  ],
  [
    scene("talk",0,2,"Meet Hanuman","Hanuman","You’ve walked through thorns barefoot, yet you carry an anklet as gently as a flower. Whom have you lost?"),
    scene("light",-4,-4,"Seal the pact with Sugriva","Sugriva","Help me reclaim my home from Vali, and every search party I command will look for Sita."),
    scene("fight",1,-8,"Stand with Sugriva against Vali","Sugriva","Kishkindha is ours again. The southern party has found a trail to the sea."),
    scene("offer",-7,-14,"Give Hanuman the signet ring","Rama","She’ll know this seal. Tell her that every day since Panchavati I have walked toward her.")
  ],
  [
    scene("jump",0,1,"Leap from the southern shore","Hanuman","Jambavan reminded me what I could do. The waves fell away beneath me, and Lanka rose through the mist."),
    scene("offer",-3,-5,"Show the ring in Ashoka grove","Sita","I know that seal. Take my jewel to Rama. Tell him I still remember the jasmine."),
    scene("take",3,-9,"Carry Sita’s jewel home","Hanuman","I found her, Rama. She is alive.")
  ],
  [
    scene("talk",0,3,"Receive Vibhishana","Vibhishana","My brother Ravana will not release her. I have left Lanka with nothing but the truth."),
    scene("take",-4,-2,"Collect a foundation stone","Nala","The tide is falling. Bring that stone to the waterline."),
    scene("offer",2,-7,"Set the first stone","Nala","One stone, then a thousand hands. By dawn, the road to Lanka stretches across the sea."),
    scene("gate",-7,-14,"Cross Rama Setu","Lakshmana","I can see the watch fires on the walls.")
  ],
  [
    scene("fight",0,1,"Hold the line against Kumbhakarna","Lakshmana","The gate is open. Rama, look out!"),
    scene("take",-5,-3,"Find the healing herb","Hanuman","I could not tell one herb from another, so I carried the mountain. Hurry, take what he needs."),
    scene("offer",3,-5,"Revive Lakshmana","Lakshmana","I heard you calling. I’m here. Leave Indrajit to me."),
    scene("fight",0,-10,"Face Ravana","Rama","When Ravana fell, the drums stopped. Across the city, I heard a single bird."),
    scene("gate",-7,-14,"Leave Lanka with Sita","Sita","Fourteen years. Do you think they’ll still know our footsteps?")
  ],
  [
    scene("talk",0,3,"Greet Bharata","Bharata","I put your sandals on the throne and counted every monsoon. Today I can finally give them back."),
    scene("light",3,-4,"Light the lamps of Ayodhya","Rama","Every door has a lamp. Even the smallest houses have made a place for us."),
    scene("offer",-7,-14,"Hear Valmiki’s final verse","Valmiki","Years later, two boys sang this journey in the court of Ayodhya. Rama listened, and heard his own life in the voices of his sons.","The song passed from one voice to another. Tonight it reached you.")
  ]
];

export const lampPromise="I lit the farewell lamp";
export const marched="I left with Lakshmana";
export function currentBeat(chapter:number,step:number,decisions:string[]):Beat|undefined{
  const beat=story[chapter-1]?.[step];
  if(chapter===10&&step===1&&decisions.includes(lampPromise))
    return {...beat,words:"Mother kept my lamp. Fourteen years later, she put it back into my hands and asked me to light the first wick."};
  if(chapter===2&&step===0&&decisions.includes(marched))
    return {...beat,words:"You came quickly. We still have time to move the children to safety. Hold Tataka here while I lead them away."};
  return beat;
}
