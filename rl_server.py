import socket
import json
import struct
import torch
import numpy as np
from stable_baselines3 import PPO

HOST = "127.0.0.1"
PORT = 8888
MODEL_PATH = "harness_logs/final_model_50000_culidu_lisan_lianxu.zip"

DEVICE = "cpu"
NUM_SEGMENTS = 30


# ---------- 网络传输 ----------
def send_json(sock, obj: dict):
    data = json.dumps(obj).encode("utf-8")
    header = struct.pack(">I", len(data))
    sock.sendall(header + data)

def recv_json(sock):
    header = b""
    while len(header) < 4:
        part = sock.recv(4 - len(header))
        if not part:
            return None
        header += part
    length = struct.unpack(">I", header)[0]

    data = b""
    while len(data) < length:
        part = sock.recv(length - len(data))
        if not part:
            return None
        data += part

    return json.loads(data.decode("utf-8"))


# ---------- 状态构造（交给 SB3 内部 GCN 处理） ----------
def build_obs_dict(state_json):
    """
    生成 MultiInputPolicy + WireGCNExtractor 所需的 obs 字典:
      {
        "x": [N,4],
        "edge_index":[2,E],
        "a_idx": int,
        "b_idx": int
      }
    """

    # ---- x: 节点特征 ----
    x = torch.zeros((NUM_SEGMENTS, 4), dtype=torch.float32)

    global_layout = state_json.get("node_features", []) if "node_features" in state_json else state_json.get("global_layout", [])
    for idx, feat in enumerate(global_layout):
        x[idx, 0] = float(feat.get('length', 0.0))
        x[idx, 1] = float(feat.get('angleToParent', 0.0))
        x[idx, 2] = float(feat.get('parentLength', 0.0))
        x[idx, 3] = float(feat.get('angleParentToGrand', feat.get('angleToparentToGrand', 0.0)))

    # ---- edge_index: 图结构 ----
    edges_raw = state_json.get("edges", [])
    edges = []
    for e in edges_raw:
        if isinstance(e, dict):
            u = int(e.get("parent", -1))
            v = int(e.get("child", -1))
        else:
            continue

        if 0 <= u < NUM_SEGMENTS and 0 <= v < NUM_SEGMENTS:
            edges.append([u, v])
            edges.append([v, u])     # 双向边

    if len(edges) == 0:
        # 若没有边，则创建 dummy 自环
        edge_index = torch.arange(NUM_SEGMENTS).repeat(2, 1)
    else:
        edge_index = torch.tensor(edges, dtype=torch.long).t().contiguous()

    # ---- 必须保持张量格式（因为 SB3 + feature extractor 用 tensor） ----
    #print("x:", x, "edge_index:", edge_index, "a_idx:", a_idx, "b_idx:", b_idx)
    obs = {
        "x": x.unsqueeze(0),                  # [1,N,4]
        "edge_index": edge_index.unsqueeze(0),# [1,2,E]
    }
    #print("obs:", obs)
    return obs


# ---------- 处理客户端 ----------
def handle_client(conn, addr, model):
    print(f"[INFO] Client connected: {addr}")

    try:
        while True:
            msg = recv_json(conn)
            if msg is None:
                print("[INFO] Client disconnected")
                break

            mtype = msg.get("type")
            data = msg.get("data")

            if mtype == "STATE":
                obs = build_obs_dict(data)  # 构建 MultiInput obs

                # 直接用 PPO 模型预测（内部自动跑 GCN）
                action, _ = model.predict(obs, deterministic=True)

                action_dict = {
                    "angle": float(action[0, 0]),
                    "distance": float(action[0, 1]),
                    "crossing": float(action[0, 2]),
                    "boundary": float(action[0, 3])
                }

                print( action_dict)
                send_json(conn, {"type": "ACTION", "data": action_dict})

            elif mtype == "QUIT":
                print("[INFO] Client requested quit")
                break

            else:
                print(f"[WARN] Unknown message type: {mtype}")

    finally:
        conn.close()
        print(f"[INFO] Connection closed: {addr}")


# ---------- 主程序 ----------
def main():
    print("[INFO] Loading PPO model...")
    model = PPO.load(MODEL_PATH, device="cuda")
    model.policy.eval()

    server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server.bind((HOST, PORT))
    server.listen(1)
    print(f"[INFO] Server listening on {HOST}:{PORT}")

    while True:
        conn, addr = server.accept()
        handle_client(conn, addr, model)

    print("[INFO] Server terminating...")
    server.close()


if __name__ == "__main__":
    main()
