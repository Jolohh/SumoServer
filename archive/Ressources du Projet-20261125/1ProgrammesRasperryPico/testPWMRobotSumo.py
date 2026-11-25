import time
from machine import Pin, PWM


# Construct PWM object, with LED on Pin(25).
'''
18	Direction Moteur A
19	Vitesse Moteur A
20	Direction Moteur B
21	Vitesse Moteur B
'''
DirMotA = Pin(Pin(18), Pin.OUT)
VitMotA = PWM(Pin(19))
DirMotB = Pin(Pin(20), Pin.OUT)
VitMotB = PWM(Pin(21))
# Set the PWM frequency.
VitMotA.freq(500)
VitMotB.freq(500)

# Fade the LED in and out a few times.
duty = 0
direction = 1
rotation = True
while (True):
    for _ in range(2 * 256): 
    #this loop is executed 8x256 times, that's all, a variable ranging
    # from 0 to (8*256) is no use     
        duty += direction
        if duty > 255:
            duty = 255
            direction = -1
        elif duty < 0:
            duty = 0
            direction = 1
        VitMotA.duty_u16(duty * duty)
        VitMotB.duty_u16(duty * duty)
        time.sleep(0.01)
    rotation = not rotation   
    DirMotA.value(rotation)
    DirMotB.value(not rotation)
    
