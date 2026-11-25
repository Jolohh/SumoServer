# coding: utf-8
import socket
server = socket.socket(socket.AF_INET, socket.SOCK_STREAM) # managing the 
server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR,1) 
server.bind(('', 17001)) # the application is responsive on the port number 17001

print("le serveur= ",server.getsockname())
response = bytearray(10) 
server.listen(10)
while True:
        while True:
                print("waiting for connection")
                client, address = server.accept() # waiting for a connection
                print ("{} connected".format( address ))
                

                while True:
                        response = client.recv(10)
                    # waiting for a message, a 10-byte buffer intended to store 10 bytes 
                     
                        client.send(b'AAA')
                    # it is necessary to send a message back
                print ("Closing")
                client.close() # closing the socket intended to recieve/send data from/to the remote host
server.close() # closing the scoket intended to mange connection  
