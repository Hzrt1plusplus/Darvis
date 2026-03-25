# """                                                                             """ #              

#     Pseudo-random number generator with linear congurence generator algorithm       #

# """                                                                             """ #

import tkinter 
import matplotlib.pyplot as plt
from matplotlib.backend_bases import key_press_handler
from matplotlib.backends.backend_tkagg import (FigureCanvasTkAgg,
                                               NavigationToolbar2Tk)
from matplotlib.figure import Figure


DEFAULT_START = 10
DEFAULT_M = 200
DEFAULT_C = 23 
DEFAULT_A = 78

class PRNG: 

    def __init__(self, start, a, c, m):
        self.x = start
        self.c = c
        self.m = m
        self.a = a 

    def get(self): 
        self.x = (self.a * self.x + self.c) % self.m 
        return self.x
    
_prngenerator = PRNG(DEFAULT_START, DEFAULT_A, DEFAULT_C, DEFAULT_M)

root = tkinter.Tk()
root.wm_title("Random number generator test")

fig = Figure(figsize=(5, 4), dpi=100)
ax = fig.add_subplot()
ax.set_xlabel("the samples")
ax.set_ylabel("PRNG generated value")
x = [i for i in range(100)]

line, = ax.plot(x, [_prngenerator.get() for _ in range(100)])

canvas = FigureCanvasTkAgg(fig, master=root) 
canvas.draw()
canvas.mpl_connect(
    "key_press_event", lambda event: print(f"you pressed {event.key}"))
canvas.mpl_connect("key_press_event", key_press_handler)

quitButton = tkinter.Button(root, text="Quit", command=root.destroy)

def update_a(newa): 
    
    newa = int(newa)

    #_prngenerator.x = DEFAULT_START
    _prngenerator.a = newa 
    line.set_data(x, [_prngenerator.get() for _ in range(100)])

    canvas.draw()

def update_c(newc): 

    newc = int(newc)

    #_prngenerator.x = DEFAULT_START
    _prngenerator.c = newc
    line.set_data(x, [_prngenerator.get() for _ in range(100)])

    canvas.draw()

def update_m(newm): 
    
    newm = int(newm)

    #_prngenerator.x = DEFAULT_START
    _prngenerator.m = newm 
    line.set_data(x, [_prngenerator.get() for _ in range(100)])

    canvas.draw()

def reset(): 
    _prngenerator.x = DEFAULT_START

resetButton = tkinter.Button(root, text="reset x", command=reset)

Aupdater = tkinter.Scale(root , from_=0, to=100, orient=tkinter.HORIZONTAL, command=update_a, label = "update a")
Cupdater = tkinter.Scale(root , from_=0, to=100, orient=tkinter.HORIZONTAL, command=update_c, label = "update c")
Mupdater = tkinter.Scale(root, from_=0, to=1000, resolution=50, orient=tkinter.HORIZONTAL, command=update_m, label = "update m")

quitButton.pack(side=tkinter.BOTTOM)
resetButton.pack(side=tkinter.BOTTOM)
Aupdater.pack(side=tkinter.BOTTOM)
Cupdater.pack(side=tkinter.BOTTOM)
Mupdater.pack(side = tkinter.BOTTOM)
canvas.get_tk_widget().pack(side=tkinter.TOP, fill=tkinter.BOTH, expand=True)
tkinter.mainloop()

