# SumoServer

## Setup (for Raspberry Pi)

Update package list and install new ones
```
sudo apt update
sudo apt install build-essential pkg-config libopencv-dev libopencv-contrib-dev
```
Build for headless server:
```
g++ -DHEADLESS serverMarker_c.cpp circleDetection.cpp getLocalIpAddresses.cpp setupUdpSocket.cpp -o serverMarker `pkg-config --cflags --libs opencv4`
```
Build for "normal" server:
```
g++ serverMarker_c.cpp circleDetection.cpp getLocalIpAddresses.cpp setupUdpSocket.cpp -o serverMarker `pkg-config --cflags --libs opencv4`
```
Run:
```
./serverMarker 0 
```

## Setup camera
Check if camra is connected:
```
ls /dev/video*
```
look for video0