import numpy as np 
import matplotlib.pyplot as plt 
import matplotlib.animation as animation 

fig = plt.figure()

#lecture de data 
with open("data.txt") as data :
    NPART, NTIME = map(int, data.readline().split(" "))
    pos = np.zeros([NPART, NTIME+1, 3]) 
    vel = np.zeros([NPART, NTIME+1, 3]) 
    gfield = np.zeros([NPART, NTIME+1, 3])
    
    lines = data.read().split("\n")
    lines.pop()
    k = 0

    for line in lines :
        coords = line.split(',')
        if k % 3 == 0 : 
            for i in range(NPART) :
                pos[i, k//3] = list(map(float, coords[i].split(" ")))

        elif k % 3 == 1 :
            for i in range(NPART) :
                vel[i, k//3] = list(map(float, coords[i].split(" ")))
        else : 
            for i in range(NPART) :
                gfield[i, k//3] = list(map(float, coords[i].split(" ")))
        k+=1


time = np.linspace(0, 1, NTIME+1);

def trajectoire_xy(I) : 
    a = fig.add_subplot()
    a.set_aspect("equal")
    for i in I : 
        x, y  = pos[i, :, 0], pos[i, :, 1]
        a.plot(x, y, "-")
       
def deviation_z(I):
    a = fig.add_subplot()
    for i in I : 
        z = pos[i, :, 2]
        a.plot(time, z, "-")

def trajectoire_3d(I) :
    a = fig.add_subplot(projection="3d")
    a.set_xlim(-2e11, 2e11)
    a.set_ylim(-2e11, 2e11)
    a.set_zlim(-2e10, 2e10)
    for i in I : 
        x, y, z = pos[i, :, 0], pos[i, :, 1], pos[i, :, 2]
        a.scatter(x, y, z, "-")

def cinematic(I = list(range(NPART)), speed=30): #speed est pris entier 
    cina = fig.add_subplot(projection="3d")
    cina.set_xlim(-2e11, 2e11)
    cina.set_ylim(-2e11, 2e11)
    cina.set_zlim(-2e10, 2e10)
    #cina.set_aspect("equal")
    
    trajs = [cina.plot(pos[i,0,0], pos[i,0,1], pos[i,0, 2],  "-")[0] for i in I] 
    
    
    def update(frame) : 
        for i in range(len(I)) : 
            #trajs[i].set_xdata(pos[i, :speed*frame:speed, 0] )
            #trajs[i].set_ydata(pos[i, :speed*frame:speed, 1] )
            trajs[i].set_data_3d(np.transpose(pos[i, :speed*frame:speed]))
        return trajs
    
    ani = animation.FuncAnimation(fig=fig, func=update, frames=NTIME//speed, interval=1)
    writervideo = animation.FFMpegWriter(fps=30) 
    #ani.save("SoleilTerreGeostat.mp4", writervideo)

    return ani

def see_sattelite(i_plan, i_sat):
    a = fig.add_subplot()
    x, y = pos[i_sat, :, 0] - pos[i_plan, :, 0], pos[i_sat, :, 1] - pos[i_plan, :, 1]
    a.plot(x,y,"-")

def see_sattelite_cin(i_plan, I_sat, speed=30):
    cina = fig.add_subplot(projection="3d")

    cina.set_xlim(-7e9, 7e9)
    cina.set_ylim(-7e9, 7e9)
    cina.set_zlim(-7e9, 7e9)

    trajs = [cina.plot(pos[i,0,0]-pos[i_plan, 0, 0], pos[i,0,1]-pos[i_plan, 0, 1], pos[i,0, 2]-pos[i_plan, 0, 2],  "-")[0] for i in I_sat] 
    
    title = cina.set_title("Temps = 0")

    def update(frame) : 
        title.set_text(f"Temps = {frame//10 * 10}")
        for i in range(len(I_sat)) : 
            trajs[i].set_data_3d(np.transpose(pos[I_sat[i], :speed*frame:speed] - pos[i_plan, :speed*frame:speed] ))
        return trajs

    ani = animation.FuncAnimation(fig=fig, func=update, frames=NTIME//speed, interval=1)
    writervideo = animation.FFMpegWriter(fps=30) 
    return ani 

#see_sattelite(1,2)
ani = see_sattelite_cin(1,[1,2,3,4], speed=10)

#ani = cinematic(speed=32)

#deviation_z([0,])
#trajectoire_xy([0, 1, 2])
plt.show()
