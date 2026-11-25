import struct
import socket

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.setsockopt(socket.SOL_SOCKET, socket.SO_BROADCAST, 1)


s.bind(("", 5000))

FMT = "<"+"h"*24
EXPECTED_BYTES = struct.calcsize(FMT)

while True:
    #print("waiting for the data", end='-\r')
    data = s.recvfrom(1024)
    data = data[0]
    
    #print("got data")
    #skip if data is wrong length
    
    if len(data) != EXPECTED_BYTES:
        continue
    
    
    data = struct.unpack(FMT,data)
    #print("unformatted data:",data)
    
        # format data
    
    #print("List len:",len(data))
    my_robot = {
            "id":data[0],
            "edgeDetection": data[1],
            "doyhoCenter":  [data[2],data[3]],
            "doyhoRadius": data[4],
            "front": [data[6],data[7]],
            "center": [data[8],data[9]],
            "back" : [data[10],data[11]],
        }    
    other_robot = {
            "id":data[12],
            "edgeDetection": data[13],
            "doyhoCenter":  [data[14],data[15],0],
            "doyhoRadius": data[16],
            "front": [data[18],data[19]],
            "center": [data[20],data[21]],
            "back" : [data[22],data[23]]
        }  
        
    #print("My_robot:",my_robot)
    
    print(f"My_robot: Front: {my_robot['front']} Center: {my_robot['center']} Back: {my_robot['back']} || Other Robot: Front: {other_robot['front']} Center: {other_robot['center']} Back: {other_robot['back']}", end="\r")
        