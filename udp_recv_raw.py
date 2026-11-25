import socket


sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.setsockopt(socket.SOL_SOCKET, socket.SO_BROADCAST, 1)

sock.bind(("", 5000))
print("bound to socket")
while True:
    # sock.sendto(bytes("hello", "utf-8"), ip_co)
    data = sock.recv(1024)
    print(data)