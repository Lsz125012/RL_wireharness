# socket_utils.py
import socket
import struct
import json

def send_json_sock(sock: socket.socket, obj: dict):
    data = json.dumps(obj).encode('utf-8')
    header = struct.pack('>I', len(data))
    sock.sendall(header + data)

def recv_json_sock(sock: socket.socket, timeout=None):
    if timeout is not None:
        sock.settimeout(timeout)

    # --- 读取 4 字节长度头 ---
    header = b''
    try:
        while len(header) < 4:
            part = sock.recv(4 - len(header))
            if not part:
                return None
            header += part
    except socket.timeout:
        return None

    length = struct.unpack('>I', header)[0]

    # --- 读取 JSON 数据 ---
    data = b''
    while len(data) < length:
        part = sock.recv(length - len(data))
        if not part:
            return None
        data += part

    try:
        return json.loads(data.decode('utf-8'))
    except:
        return None
