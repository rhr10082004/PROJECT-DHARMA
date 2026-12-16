"""Render the original 32-second Sarayu at Dawn menu loop. Requires NumPy."""
from pathlib import Path
import wave
import numpy as np

rate = 32000
mix = np.zeros((32 * rate, 2))
rng = np.random.default_rng(2718)


def voice(start, frequency, duration, pan, level, flute=False):
    t = np.arange(int(duration * rate)) / rate
    # A short upward glide and delayed vibrato on the sustained melody.
    phase = 2*np.pi*frequency*t
    if flute:
        phase += 0.22*np.sin(2*np.pi*5.1*t)*np.minimum(1, t*2)
        phase += 0.006*frequency*np.exp(-t*19)
        tone = np.sin(phase) + .17*np.sin(phase*2) + .04*np.sin(phase*3)
        breath = np.convolve(rng.normal(size=t.size), np.ones(16)/16, mode="same")
        tone += .115*breath
        env = np.minimum(1,t*7)*np.minimum(1,(duration-t)*2.6)*np.exp(-t*.31)
    else:
        tone = sum(np.sin(i*phase+.0004*i*i*phase)*np.exp(-t*i*.19)/i for i in range(1,8))
        env = (1-np.exp(-180*t))*np.exp(-.73*t)*np.minimum(1,(duration-t)*2)
    frames = (np.arange(t.size) + int(start*rate)) % len(mix)
    mix[frames] += (level*tone*env)[:,None]*np.sqrt([1-pan,pan])


for i in range(16):
    voice(i*2, [110,146.832,146.832,73.416][i%4], 6, .23 if i%2 else .77, .46)
for i, phrase in enumerate([[0,2,4,7,4,2],[2,4,7,9,7,4],[7,9,12,11,9,7],[4,2,4,2,0,-5]]):
    for j, step in enumerate(phrase):
        start = i*8 + [.35,1.8,2.38,3.1,5.45,6.28][j]
        hz = 293.664 * 2**(step/12)
        voice(start,hz,[1.64,.8,.86,2.23,.92,1.72][j],.46,.34,True)
        if j in (0,3,5):
            voice(start+.033,hz/2,4,.68,.3)
            voice(start+.2,hz*1.5,3,.22,.09)
for delay, amount in [(.19,.14),(.38,.09),(.55,.075),(.94,.052)]:
    mix += amount*np.roll(mix[:,::-1],int(rate*delay),axis=0)
pcm = np.rint(25700*mix/np.max(np.abs(mix))).astype("<i2")
path = Path(__file__).resolve().parents[2]/"public/assets/sarayu-at-dawn.wav"
with wave.open(str(path),"wb") as stream:
    stream.setparams((2,2,rate,0,"NONE",""))
    stream.writeframes(pcm.tobytes())
