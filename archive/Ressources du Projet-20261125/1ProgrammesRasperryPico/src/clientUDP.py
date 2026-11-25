"""
Raspberry Pi Pico W/MicroPython exercise:
A simple socket client connect to HC-25

ref:
Raspberry Pi Pico W official book:
Connecting to the Internet with Raspberry Pi Pico W
"""

import time
import network
import socket
import rp2
import ubinascii
from machine import Pin

led = Pin('LED', Pin.OUT)
print('Blinking LED Example')


ssid = 'sumoProject'
password = 'bouter20XX'


rp2.country('FR')
wlan = network.WLAN(network.STA_IF)
wlan.active(True)

# See the MAC address in the wireless chip OTP
mac = ubinascii.hexlify(network.WLAN().config('mac'),':').decode()
print('mac = ' + mac)



wlan.connect(ssid, password)


while not wlan.isconnected():
    print("Waiting to connect:", end='*\r')
    time.sleep(0.5)
    print("Waiting to connect:", end='-\r')
    time.sleep(0.5)
 
print(wlan.ifconfig())
print("my IP:", wlan.ifconfig()[0])



s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.setsockopt(socket.SOL_SOCKET, socket.SO_BROADCAST, 1)


s.bind(("0.0.0.0", 5000))


while True:
    # sock.sendto(bytes("hello", "utf-8"), ip_co)
    print("waiting for the data", end='-\r')
    data = s.recvfrom(1024)
    print(data)
    led.value(not led.value())


