import Link from "next/link";

export default function DownloadPage() {
  return (
    <main className="landing" style={{ padding: "8vw" }}>
      <section className="hero" style={{ margin: 0, maxWidth: "760px" }}>
        <p className="eyebrow">Native Windows release</p>
        <h1 style={{ fontSize: "clamp(42px,7vw,84px)" }}>Play <span>Offline</span></h1>
        <p className="tagline">
          The Ramayana is being developed as a native Unreal Engine 5 application. A packaged Windows build will be linked here only after an actual build completes and launches.
        </p>
        <div className="menu-grid" style={{ gridTemplateColumns: "repeat(2,1fr)", maxWidth:"700px", marginTop:"24px" }}>
          <div className="menu-grid" style={{ display:"block", textDecoration:"none" }}>
            <b>Windows Build</b>
            <small>Not available until Unreal Engine 5 is installed and packaged</small>
          </div>
          <Link className="menu-grid" href="/play" style={{ textDecoration:"none" }}>
            <b>Browser Vertical Slice</b>
            <small>Playable procedural fallback while the native build is prepared</small>
          </Link>
        </div>
        <div className="hero-actions">
          <Link className="primary-action" href="/play">Open Browser Game</Link>
          <Link className="secondary-action" href="/">Main Menu</Link>
        </div>
      </section>
    </main>
  );
}
