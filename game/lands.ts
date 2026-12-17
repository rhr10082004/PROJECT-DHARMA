export type Solid={x:number;z:number;r:number};
export const trunks:Solid[]=[];
export const garden:Solid[]=[];
export const lands=["Ayodhya","Dandaka Forest","Panchavati","Kishkindha","Setu Coast","Lanka"];
export const chapterLand=(chapter:number)=>[0,1,0,2,2,3,4,4,5,0][chapter-1]??0;
export const bounds=(land:number)=>land===0?[11.7,16]:[29,29];

export function blocked(x:number,z:number,land:number){
  const [w,d]=bounds(land);
  if(Math.abs(x)>w||Math.abs(z)>d)return true;
  if(land===0&&Math.abs(x)>5.46&&Math.abs(x)<10.65&&z>-7.6&&z<9.6)return true;
  if(land!==0&&Math.abs(Math.abs(x+7)-2)<1.05&&Math.abs(z+14)<1)return true;
  if(land===1||land===3){
    const offset=Math.abs(x-(land===3?11:-13));
    if((Math.abs(offset-2.9)<1.95&&Math.abs(z+9)<3)||(offset<4.25&&Math.abs(z+11.9)<1.6))return true;
  }
  if(land===3&&(Math.hypot(x-5.3,z-1.4)<2.6||Math.hypot(x+4.3,z-1)<1.8))return true;
  if(land===0&&(Math.hypot(x-3.87,z-13)<1.86||Math.hypot(x+3.14,z-12.73)<1.4))return true;
  if(land===2&&(Math.hypot(x-6.3,z-17.4)<2.6||Math.hypot(x+3.3,z-17)<1.8))return true;
  if(land===4)return Math.abs(x)>4.5&&z<11&&z>-19&&!(x<0&&x>=-10&&Math.abs(z+14)<2);
  if(land===5&&z< -18)return true;
  return (land===0?garden:trunks).some(o=>(x-o.x)**2+(z-o.z)**2<o.r**2);
}
// Small steps prevent quick dodges from skipping narrow obstacles. Slide along free axes.
export function walk(x:number,z:number,dx:number,dz:number,land:number){
  const steps=Math.max(1,Math.ceil(Math.hypot(dx,dz)/.18));
  for(let i=0;i<steps;i++){
    if(!blocked(x+dx/steps,z,land))x+=dx/steps;
    if(!blocked(x,z+dz/steps,land))z+=dz/steps;
  }
  return [x,z];
}
