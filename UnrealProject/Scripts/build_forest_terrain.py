"""Author a 504 m landscape, weight layers and prop layout in Unreal coordinates."""
from pathlib import Path
import json
import os
import numpy as np

ROOT = Path(os.getenv("PD_FOREST_SOURCE","D:/GameDevelopment/AssetLibrary/Forest"))
SIZE = 505
AXIS = np.arange(SIZE)-252


def noise(rng, size):
    grid = rng.standard_normal((size,size))
    u = np.linspace(0,size-1.000001,SIZE)
    i = u.astype(int)
    blend = (u-i)**2*(3-2*(u-i))
    rows = grid[:,i]*(1-blend)+grid[:,i+1]*blend
    return rows[i,:]*(1-blend[:,None])+rows[i+1,:]*blend[:,None]


def generate():
    rng = np.random.default_rng(117)
    x,y = np.meshgrid(AXIS,AXIS)
    # A winding approach from the southern riverbank to a clearing at (0, 70).
    route = 12*np.sin(y/29)+7*np.sin(y/14)
    river = -40+10*np.sin(y/38)+7*np.sin(y/21)
    bed = np.abs(x-river)
    clearing = np.hypot(x,y-70)
    mountains = sum(noise(rng,k)*a for k,a in [(5,13),(11,6),(25,2.4),(58,.85),(140,.28),(320,.085)])
    grade = .025*y
    z = grade + 6 + mountains + 23*(np.abs(x)/252)**1.55
    path = np.exp(-(np.abs(x-route)/3.2)**2)
    quiet = np.exp(-(np.abs(x-route)/21)**2)
    z = z*(1-quiet)+quiet*(grade+.24*np.sin(y/13)+noise(rng,66)*.13)
    meadow = np.clip((44-clearing)/20,0,1)
    meadow = meadow*meadow*(3-2*meadow)
    z = z*(1-meadow)+meadow*(1.8+.009*x+.22*noise(rng,32))
    bank = np.exp(-(bed/10)**3)
    z = z*(1-bank)+bank*(grade-1.6+np.minimum(1.9,bed**2*.084))
    z = z.clip(-60,60)
    slope = np.hypot(*np.gradient(z))
    wet = np.clip((6-bed)/2,0,1)
    rock = np.clip((slope-.35)*1.8,0,1)*(1-wet)
    dirt = path*(1-rock-wet)*(1-meadow)
    leaf = np.maximum(0,1-rock-wet-dirt)
    # UE Landscape Z scale 25 cm gives +/-64 m and 512 increments per metre.
    output=ROOT/"terrain"
    output.mkdir(parents=True,exist_ok=True)
    encoded=np.rint(z*512+32768).astype("<u2")
    encoded.tofile(output/"TatakaGrove.r16")
    for key,values in dict(Riverbed=wet,Cliff=rock,Trail=dirt,LeafLitter=leaf).items():
        np.rint(values*255).astype("u1").tofile(output/(key+".r8"))
    props=[]
    for _ in range(1700):
        row,col=rng.integers(16,SIZE-16,2)
        if abs(x[row,col])>85 or not -200<y[row,col]<152:continue
        if path[row,col]>.12 or clearing[row,col]<28 or bed[row,col]<4 or slope[row,col]>.65:continue
        px,py=int(x[row,col]),int(y[row,col])
        if any((a["x"]-px)**2+(a["y"]-py)**2<36 for a in props):continue
        model=rng.choice(["rock_moss_set_01","root_cluster_01","dead_tree_trunk"],p=[.65,.22,.13])
        props.append(dict(x=px,y=py,z=round(float(z[row,col]),3),yaw=round(float(rng.uniform(-180,180)),2),
                          scale=round(float(rng.uniform(.76,1.22)),3),model=str(model)))
    # Keep trunks off the walking line, in the river margin and around the clearing.
    trunks=[]
    for _ in range(3600):
        row,col=rng.integers(10,SIZE-10,2)
        px,py=int(x[row,col]),int(y[row,col])
        if abs(px)>105 or not -215<py<170:continue
        if abs(px-route[row,col])<5 or clearing[row,col]<25 or bed[row,col]<5 or slope[row,col]>.7:continue
        if any((a["x"]-px)**2+(a["y"]-py)**2<64 for a in trunks):continue
        if any((a["x"]-px)**2+(a["y"]-py)**2<9 for a in props):continue
        trunks.append(dict(x=px,y=py,z=round(float(z[row,col]-.12),3),yaw=int(rng.integers(-180,180)),
                           scale=round(float(rng.uniform(.68,1.14)),3),model=str(rng.choice(["island_tree_01","island_tree_02"]))))
    props.extend(trunks)
    for py in range(-180,42):
        row=py+252
        for side in (-1,1):
            px=int(round(route[row,0]+side*rng.uniform(2.7,6.8)))
            if bed[row,px+252]<5 or clearing[row,px+252]<26:continue
            props.append(dict(x=px,y=py,z=round(float(z[row,px+252]),3),yaw=int(rng.integers(-180,180)),
                              scale=round(float(rng.uniform(.6,1.3)),3),model="fern_02"))
    # River spline samples are in metres. Flow is toward decreasing Y.
    water=[(round(float(river[i,0]),3),int(AXIS[i]),round(float(grade[i,0]-.48),3)) for i in range(504,-1,-6)]
    (output/"layout.json").write_text(json.dumps(dict(props=props,river=water),indent=1))
    readback=np.fromfile(output/"TatakaGrove.r16",dtype="<u2").reshape((SIZE,SIZE))
    assert np.max(abs((readback.astype(float)-32768)/512-z)) < .001
    assert np.allclose(rock+leaf+wet+dirt,1)
    assert np.max(slope[clearing<22])<.2
    assert min(bed[(path>.9)&(y> -200)&(y<152)])>6
    assert len(props)>40
    print(len(props),"prop transforms,",len(water),"river spline points, arena max grade",round(float(np.max(slope[clearing<22])),3))


if __name__=="__main__":
    generate()
