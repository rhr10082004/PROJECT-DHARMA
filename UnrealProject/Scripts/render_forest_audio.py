"""Render original periodic forest beds and Tataka cues to the local source library."""
import wave
import numpy as np
from fetch_forest import ROOT

RATE = 48000
OUT = ROOT / "audio"


def band(rng, n, low, high):
    f = np.fft.rfftfreq(n, 1/RATE)
    spectrum = np.fft.rfft(rng.standard_normal(n))
    spectrum *= np.minimum(1, f/low)**2 / (1 + (f/high)**6)
    samples = np.fft.irfft(spectrum, n)
    return samples / samples.std()


def write(name, channels, loop=False):
    x = np.column_stack(channels)
    x -= x.mean(axis=0)
    x *= .72 / np.max(np.abs(x))
    pcm = np.rint(x*32767).astype("<i2")
    file = OUT / (name+".wav")
    with wave.open(str(file), "wb") as w:
        w.setparams((len(channels),2,RATE,0,"NONE","not compressed"))
        w.writeframes(pcm.tobytes())
    with wave.open(str(file), "rb") as w:
        data = np.frombuffer(w.readframes(w.getnframes()), "<i2").reshape(pcm.shape)
        assert w.getframerate()==RATE and np.array_equal(data,pcm)
        if loop:
            assert np.all(abs(x[0]-x[-1]) < 5*np.std(np.diff(x,axis=0),axis=0))
        else:
            assert np.max(np.abs(data[[0,-1]])) < 20
        print(name, len(x)/RATE, "seconds",len(channels),"channels",round(10*np.log10(np.mean(x*x)),2),"dBFS RMS")


def beds(rng):
    n = 36*RATE
    t = np.arange(n)/RATE
    phase = 2*np.pi*t/36
    wind = band(rng,n,110,420) * (.34+.14*np.sin(phase*3)+.07*np.cos(phase*7))
    canopy = []
    for side in range(2):
        leaves = band(rng,n,1300,5200)*(.09+.055*np.cos(phase*5+side)+.03*np.sin(phase*13))
        insects = .025*np.sin(phase*(151200+side*828))*(.5+.5*np.sin(phase*684))**4
        canopy.append(wind+leaves+insects+band(rng,n,330,1200)*.12)
    for start,pan,pitch in [(3,.2,1650),(10,.74,1390),(22,.43,1700),(30,.83,1280)]:
        for offset,ratio in [(0,1),(.24,1.12),(.59,.93)]:
            a=int((start+offset)*RATE)
            u=t[:9600]
            call=np.sin(np.pi*u/.2)**2*np.sin(2*np.pi*pitch*ratio*(u+u*u-5*u**3))
            for i,gain in enumerate((1-pan,pan)):
                canopy[i][a:a+len(u)]+=.42*gain*call
    write("Canopy",canopy,True)
    stream=band(rng,n,300,1800)*.34+band(rng,n,1600,6200)*(.19+.04*np.cos(phase*11))
    for _ in range(1700):
        a=rng.integers(0,n-4800)
        u=t[:4800]
        bubble=np.sin(2*np.pi*rng.uniform(380,1550)*(u+2*u*u))
        stream[a:a+4800]+=bubble*np.exp(-u*85)*np.minimum(1,u*2000)*rng.uniform(.08,.62)
    write("River",[stream],True)


def cues(rng):
    for name,duration,base,top in [("Sweep",.78,200,2100),("Stonefall",1.32,80,550),
                                     ("DustVeil",1.15,720,4200),("Echo",1.45,190,1050),("Impact",.85,55,270)]:
        n=round(RATE*duration)
        u=np.linspace(0,1,n)
        env=np.sin(np.pi*u)**.6
        if name=="Impact":
            env=(1-np.exp(-u*480))*np.exp(-u*8)*(1-u)
        elif name=="Echo":
            env*=.08+.92*np.sin(2*np.pi*u)**4
        else:
            env*=.18+u**2
        tone=np.sin(2*np.pi*duration*base*(u-.36*u*u))
        sound=env*(band(rng,n,base,top)+.45*tone)
        if name=="Stonefall":
            sound+=env*band(rng,n,1000,4000)*np.cos(17*np.pi*u)**12
        write(name,[sound])


if __name__=="__main__":
    OUT.mkdir(parents=True, exist_ok=True)
    rng=np.random.default_rng(20026)
    beds(rng)
    cues(rng)
