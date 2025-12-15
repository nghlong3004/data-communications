import socket
from abc import ABC, abstractmethod

class INetworkClient(ABC):
    @abstractmethod
    def connect(self, ip: str, port: int): pass
    
    @abstractmethod
    def disconnect(self): pass
    
    @abstractmethod
    def send(self, data: bytes): pass
    
    @abstractmethod
    def receive(self, buffer_size: int) -> bytes: pass
    
    @abstractmethod
    def is_connected(self) -> bool: pass

class TcpNetworkClient(INetworkClient):
    def __init__(self):
        self._sock = None
        self._connected = False

    def connect(self, ip: str, port: int):
        self._sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self._sock.settimeout(3)
        self._sock.connect((ip, port))
        self._connected = True

    def disconnect(self):
        if self._sock:
            self._sock.close()
        self._connected = False
        self._sock = None

    def send(self, data: bytes):
        if self._sock:
            self._sock.send(data)

    def receive(self, buffer_size: int) -> bytes:
        if self._sock:
            return self._sock.recv(buffer_size)
        return b''

    def is_connected(self) -> bool:
        return self._connected