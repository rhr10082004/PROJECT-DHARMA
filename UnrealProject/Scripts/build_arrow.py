"""Author a metre-scale, tip-pivoted arrow. glTF +X follows the shaft toward the point."""
import json
import math
import struct
import numpy as np
from fetch_forest import ROOT

MATERIALS = [
    ("Cane", [.33,.129,.041], 0,.49),
    ("Forged iron", [.25,.28,.31], .91,.29),
    ("Brass", [.76,.41,.095], .88,.33),
    ("Lac", [.27,.019,.009], 0,.31),
    ("Ivory feather", [.77,.62,.41], 0,.74),
    ("Umber feather", [.103,.043,.017], 0,.72),
]
faces = [[] for _ in MATERIALS]


def tri(m,a,b,c):
    faces[m].append((a,b,c))


def surface(m,profile,n=24):
    # Turn the profile about X, with closed ends at zero radius.
    def ring(x,r,i):
        angle=2*math.pi*i/n
        return (x,r*math.cos(angle),r*math.sin(angle))
    for (x,r),(u,s) in zip(profile,profile[1:]):
        for i in range(n):
            a,b,c,d=ring(x,r,i),ring(x,r,i+1),ring(u,s,i+1),ring(u,s,i)
            if r: tri(m,a,b,c)
            if s: tri(m,a,c,d)


def model():
    surface(0,[(-.82,0),(-.82,.0036),(-.8,.0042),(-.38,.0048),(-.08,.0041),(-.06,0)])
    surface(3,[(-.82,0),(-.82,.0042),(-.816,.0048),(-.8,.0044),(-.797,0)])
    surface(1,[(-.093,0),(-.092,.0052),(-.073,.005),(-.059,.0038),(-.01,.0012),(0,0)])
    # A double bevel, swept shoulders and a raised midrib.
    for side in (-1,1):
        for face in (-1,1):
            spine=(-.051,0,.005*face)
            outline=[(0,0,0),(-.042,.014*side,0),(-.069,.017*side,0),(-.059,.006*side,0),(-.069,0,0)]
            for a,b in zip(outline,outline[1:]):
                if side*face>0: tri(1,spine,a,b)
                else: tri(1,spine,b,a)
    for x in (-.794,-.666,-.121):
        surface(3,[(x,0),(x,.0049),(x+.023,.0049),(x+.023,0)])
        for edge in (x+.002,x+.006,x+.019):
            surface(2,[(edge,.0048),(edge+.0003,.0052),(edge+.0014,.0052),(edge+.0017,.0048)])
    # Three helical vanes. Alternate pigment at the tip and break the trailing edge into barbs.
    for vane in range(3):
        def barb(t,h):
            angle=vane*2*math.pi/3+.31*t
            width=.016*(math.sin(math.pi*t)**.56)*(1.32-.75*t)
            radius=.0039+h*width
            return (-.777+.118*t-h*width*.68,radius*math.cos(angle),radius*math.sin(angle))
        for i in range(72):
            t,u=i/72,(i+1)/72
            m=5 if vane==0 or 12<=i<18 or 24<=i<27 else 4
            a,b,c,d=barb(t,0),barb(u,0),barb(u,.94),barb(t,1)
            if i<71: tri(m,a,b,c)
            if i>0: tri(m,a,c,d)


def export():
    model()
    data=bytearray()
    parts=[]
    doc=dict(asset=dict(version="2.0",generator="Project Dharma"),scene=0,scenes=[dict(nodes=[0])],
             nodes=[dict(mesh=0,name="SM_RoyalArrow")],meshes=[dict(name="SM_RoyalArrow",primitives=parts)],
             materials=[],accessors=[],bufferViews=[])
    def attribute(arr):
        idx=len(doc["accessors"])
        doc["bufferViews"].append(dict(buffer=0,byteOffset=len(data),byteLength=arr.nbytes,target=34962))
        doc["accessors"].append(dict(bufferView=idx,componentType=5126,count=len(arr),type="VEC3",
                                    min=arr.min(axis=0).tolist(),max=arr.max(axis=0).tolist()))
        data.extend(arr.tobytes())
        return idx
    for i,(name,color,metal,rough) in enumerate(MATERIALS):
        doc["materials"].append(dict(name=name,doubleSided=True,pbrMetallicRoughness=dict(
            baseColorFactor=color+[1],metallicFactor=metal,roughnessFactor=rough)))
        a=np.array(faces[i],dtype="<f4")
        normal=np.cross(a[:,1]-a[:,0],a[:,2]-a[:,0])
        lengths=np.linalg.norm(normal,axis=1)
        assert np.all(lengths>1e-12),name
        normals=np.repeat(normal/lengths[:,None],3,axis=0)
        parts.append(dict(attributes=dict(POSITION=attribute(a.reshape(-1,3)),NORMAL=attribute(normals)),material=i))
    doc["buffers"]=[dict(byteLength=len(data))]
    meta=json.dumps(doc,separators=(",",":")).encode()
    meta+=b" "*(-len(meta)%4)
    glb=struct.pack("<4sIIII",b"glTF",2,28+len(meta)+len(data),len(meta),0x4e4f534a)+meta
    glb+=struct.pack("<II",len(data),0x004e4942)+data
    ROOT.mkdir(exist_ok=True,parents=True)
    (ROOT/"SM_RoyalArrow.glb").write_bytes(glb)
    print("Royal arrow",sum(map(len,faces)),"triangles,",len(glb),"bytes")


if __name__=="__main__":
    export()
