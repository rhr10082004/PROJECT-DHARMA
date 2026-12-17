"""Independent ideal-flight check. Unreal collision and frame stepping require a playtest."""
import numpy as np

distance,height,speed = np.mgrid[50:5001:50,-500:501:50,3200:4301:100].astype(float)
gravity = 176.4
b = speed**2 - gravity*height
r2 = distance**2 + height**2
time = np.sqrt(2*r2 / (b + np.sqrt(b*b-gravity**2*r2)))
angle = np.arctan2(height + .5*gravity*time**2,distance)
arrival = distance/(speed*np.cos(angle))
miss = abs(speed*np.sin(angle)*arrival - .5*gravity*arrival**2 - height)
if not np.all(miss < .001):
    raise ValueError("Trajectory regression")
print(distance.size, "ideal trajectories validated, max error in cm", miss.max())
