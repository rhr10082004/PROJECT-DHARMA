import Link from "next/link";

export default function MapPage(){
  return <main className="landing" style={{padding:"8vw"}}>
    <section className="hero" style={{margin:0,width:"100%"}}>
      <p className="eyebrow">Original world map</p><h1 style={{fontSize:"clamp(42px,7vw,84px)"}}>Five <span>Regions</span></h1>
      <div className="menu-grid" style={{maxWidth:"900px",marginTop:"28px"}}>
        {["Sravana Forest","Emberwood","Suncrest Highlands","Lanka of Embers","Dharma Battlefield"].map((region,i)=><Link key={region} className="menu-grid" href="/play" style={{textDecoration:"none"}}><b>{i+1}. {region}</b><small>Fictional open-world region</small></Link>)}
      </div><div className="hero-actions"><Link className="primary-action" href="/play">Enter Game</Link></div>
    </section>
  </main>;
}
