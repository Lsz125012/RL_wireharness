# remote_harness_env_gcn.py
import numpy as np
import socket
import gymnasium as gym
from gymnasium import spaces
import glob
import json
import os
import torch

from socket_utils import send_json_sock, recv_json_sock

class RemoteHarnessEnvGCN(gym.Env):
    """
    新环境: 不再使用 GCN
    输出原始节点特征和边列表，供策略网络内部的 GCN 使用
    """
    metadata = {'render.modes': ['human']}

    def __init__(self, host='127.0.0.1', port=8888,
                 dataset_dir="./dataset", shuffle=True,
                 num_segments=30, device='cpu'):
        super().__init__()
        self.host = host
        self.port = port
        self.sock = None

        self.num_segments = int(num_segments)
        self.device = torch.device(device)

        # dataset
        self.layout_files = sorted(glob.glob(os.path.join(dataset_dir, "*.json")))
        if len(self.layout_files) == 0:
            raise RuntimeError(f"数据集目录为空: {dataset_dir}")
        self.shuffle = shuffle
        self.file_index = 0
        if shuffle:
            np.random.shuffle(self.layout_files)

        # observation: dict containing x, edge_index, a_idx, b_idx
        self.observation_space = spaces.Dict({
            'x': spaces.Box(low=-np.inf, high=np.inf, shape=(self.num_segments, 4), dtype=np.float32),
            'edge_index': spaces.Box(low=0, high=self.num_segments-1, shape=(2, (self.num_segments - 1)*2), dtype=np.int64),
        })

        # action 4-d
        self.action_space = spaces.Box(
            low=np.array([0.1] * 4, dtype=np.float32),
            high=np.array([2.0] * 4, dtype=np.float32),
            dtype=np.float32
        )

        self.last_violation = None
        self.current_obs = None
        self.terminated = False
        self.seq = 0

    def _connect(self):
        if self.sock:
            try: self.sock.close()
            except: pass
        self.sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.sock.settimeout(300)
        self.sock.connect((self.host, self.port))

    def _build_graph_from_json(self, data):
        N = self.num_segments
        x = torch.zeros((N, 4), dtype=torch.float32, device=self.device)

        # 节点特征
        global_layout = data.get("node_features", []) if "node_features" in data else data.get("global_layout", [])
        for idx, feat in enumerate(global_layout):
            x[idx, 0] = float(feat.get('length', 0.0))
            x[idx, 1] = float(feat.get('angleToParent', 0.0))
            x[idx, 2] = float(feat.get('parentLength', 0.0))
            x[idx, 3] = float(feat.get('angleParentToGrand', feat.get('angleToparentToGrand', 0.0)))

        # 边
        edges_raw = data.get('edges', [])
        edges = []
        for e in edges_raw:
            if isinstance(e, dict):
                u, v = int(e.get('parent', -1)), int(e.get('child', -1))
            elif isinstance(e, (list, tuple)) and len(e) >= 2:
                u, v = int(e[0]), int(e[1])
            else:
                continue
            if 0 <= u < N and 0 <= v < N:
                edges.append((u, v))

        # 双向边
        bidir = []
        for u, v in edges:
            bidir.append([u, v])
            bidir.append([v, u])

        if len(bidir) == 0:
            edge_index = torch.arange(N, device=self.device).unsqueeze(0).repeat(2, 1)
        else:
            edge_index = torch.tensor(bidir, dtype=torch.long, device=self.device).t().contiguous()
            if edge_index.ndim != 2 or edge_index.shape[0] != 2:
                edge_index = edge_index.view(2, -1)

        return x, edge_index

    def _compute_obs_from_graph(self, data):
        x, edge_index = self._build_graph_from_json(data)

        # !!!关键修复：a_idx / b_idx 必须用 numpy，否则 SB3 会自动变成 0!!!
        #print("x:", x)
        return {
            'x': x.cpu().numpy(),
            'edge_index': edge_index.cpu().numpy(),
        }

    def reset(self, seed=None, options=None):
        if not self.sock or self.sock.fileno() == -1:
            self._connect()

        self.last_violation = None
        self.current_obs = None
        self.terminated = False
        self.seq = 0

        layout_path = self.layout_files[self.file_index]
        with open(layout_path, "r", encoding="utf-8") as f:
            layout = json.load(f)

        self.file_index += 1
        if self.file_index >= len(self.layout_files):
            self.file_index = 0
            if self.shuffle:
                np.random.shuffle(self.layout_files)

        send_json_sock(self.sock, {"type": "INIT_LAYOUT", "data": layout})
        msg = recv_json_sock(self.sock, timeout=300)

        if msg is None:
            raise RuntimeError("服务器未响应 INIT_LAYOUT")

        mtype = msg.get("type")
        if mtype in ("INIT_VIOLATION", "VIOLATION", "STATE"):
            self.current_obs = self._compute_obs_from_graph(msg["data"])
        else:
            raise RuntimeError(f"未知消息类型: {mtype}")

        return self.current_obs, {}

    def step(self, action):
        self.seq += 1
        action_dict = {
            "angle": float(action[0]),
            "distance": float(action[1]),
            "crossing": float(action[2]),
            "boundary": float(action[3]),
            "seq": self.seq
        }
        #print(action_dict)
        send_json_sock(self.sock, {"type": "ACTION", "data": action_dict})

        violation_msg = None
        while True:
            msg = recv_json_sock(self.sock, timeout=300)
            if msg is None:
                raise RuntimeError("等待 VIOLATION 超时")
            mtype = msg["type"]
            if mtype in ("VIOLATION", "INIT_VIOLATION"):
                violation_msg = msg
                break
            if mtype == "EPISODE_END":
                self.terminated = True
                return self.current_obs, 0.0, True, False, {}

        reward = float(violation_msg["data"]["count"])

        while True:
            msg = recv_json_sock(self.sock, timeout=300)
            if msg is None:
                raise RuntimeError("等待下一 STATE 超时")
            mtype = msg["type"]
            if mtype == "STATE":
                self.current_obs = self._compute_obs_from_graph(msg["data"])
                break
            if mtype == "EPISODE_END":
                self.terminated = True
                break

        done = self.terminated
        return self.current_obs, reward, done, False, {}

    def close(self):
        try:
            if self.sock:
                send_json_sock(self.sock, {"type": "QUIT"})
                self.sock.close()
        except:
            pass
        self.sock = None
