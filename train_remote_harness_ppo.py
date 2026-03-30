# train_harness_gcn_ppo_single_env.py

import torch
import torch.nn as nn
import torch.nn.functional as F
import numpy as np
from stable_baselines3 import PPO
from stable_baselines3.common.logger import configure
from stable_baselines3.common.callbacks import BaseCallback
from stable_baselines3.common.torch_layers import BaseFeaturesExtractor

from torch_geometric.data import Data,Batch
from torch_geometric.nn import GCNConv, global_mean_pool

from env_remote_harness import RemoteHarnessEnvGCN


# ------------------------------------------------
#     单环境版本 GCN 提取器 —— 已完全修好
# ------------------------------------------------
# class WireGCNExtractor(BaseFeaturesExtractor):
#     """
#     单环境版本：
#     - obs 永远是 1 张图
#     - SB3 虽然加 batch，但 batch=1
#     """

#     def __init__(self, observation_space, hidden_dim=64, gcn_layers=2, device='cpu'):
#         super().__init__(observation_space, features_dim=hidden_dim * 3)

#         self.hidden_dim = hidden_dim
#         self.device = torch.device(device)

#         self.gcn1 = GCNConv(4, hidden_dim)
#         self.gcn2 = GCNConv(hidden_dim, hidden_dim)

#     def forward(self, obs):
#         x = obs["x"][0].to(self.device)
#         print("x:", x)
#         edge_index = obs["edge_index"][0].to(self.device).long()

#         # 这里 SB3 会把环境里的 np.array(a_idx) 转成 shape=[1] 的 tensor
#         a_idx = int(obs["a_idx"][0].item())
#         b_idx = int(obs["b_idx"][0].item())


#         graph = Data(x=x, edge_index=edge_index)

#         h = F.relu(self.gcn1(graph.x, graph.edge_index))
#         h = F.relu(self.gcn2(h, graph.edge_index))

#         graph_feature = h.mean(dim=0)
#         hA = h[a_idx]
#         hB = h[b_idx]
#         print("hA:", hA, "hB:", hB, "a_idx:", a_idx, "b_idx:", b_idx)

#         out = torch.cat([graph_feature, hA, hB], dim=0)
#         return out.unsqueeze(0)
# GCN 特征提取器（安全版


# class WireGCNExtractor(BaseFeaturesExtractor):
#     """
#     支持单环境 rollout (batch=1) 和 PPO minibatch > 1
#     仅使用 A/B 两个节点的特征，输出维度 = hidden_dim*2
#     """
#     def __init__(self, observation_space, hidden_dim=64, gcn_layers=2, device='cpu'):
#         super().__init__(observation_space, features_dim=hidden_dim*2)
#         self.hidden_dim = hidden_dim
#         self.device = torch.device(device)

#         self.gcn1 = GCNConv(4, hidden_dim)
#         self.gcn2 = GCNConv(hidden_dim, hidden_dim)

#     def forward(self, obs):
#         """
#         obs: dict of numpy arrays, shape [batch, ...]
#         """
#         # 将 batch 中每个样本转成 PyG Data 对象
#         graphs = []
#         batch_size = obs["x"].shape[0]
#         for i in range(batch_size):
#             x = torch.tensor(obs["x"][i], dtype=torch.float32, device=self.device)
#             edge_index = torch.tensor(obs["edge_index"][i], dtype=torch.long, device=self.device)
#             a_idx = int(obs["a_idx"][i])
#             b_idx = int(obs["b_idx"][i])
#             data = Data(x=x, edge_index=edge_index)
#             data.a_idx = a_idx
#             data.b_idx = b_idx
#             graphs.append(data)

#         # for i in range(batch_size):
#         #     x = obs["x"][i].to(self.device)
#         #     edge_index = obs["edge_index"][i].long().to(self.device)
#         #     a_idx = int(obs["a_idx"][i])
#         #     b_idx = int(obs["b_idx"][i])

#         #     data = Data(x=x, edge_index=edge_index)
#         #     data.a_idx = a_idx
#         #     data.b_idx = b_idx
#         #     graphs.append(data)
#         # Batch 拼接
#         batch_graph = Batch.from_data_list(graphs)
#         # 全局池化，将布局中的所有节点特征聚合成一个向量
#         #graph_feature = global_mean_pool(batch_graph.x, batch_graph.batch)

#         # GCN 前向
#         h = F.relu(self.gcn1(batch_graph.x, batch_graph.edge_index))
#         h = F.relu(self.gcn2(h, batch_graph.edge_index))

#         # 提取每个图的 A/B 节点
#         outs = []
#         for i in range(batch_size):
#             # batch_graph.batch 保存每个节点属于哪张图
#             mask = batch_graph.batch == i
#             h_i = h[mask]
#             a_idx = graphs[i].a_idx
#             b_idx = graphs[i].b_idx
#             hA = h_i[a_idx]
#             hB = h_i[b_idx]
#             outs.append(torch.cat([hA, hB], dim=0))
#         #print(x,edge_index,a_idx,b_idx,hA,hB)

#         return torch.stack(outs, dim=0)

class WireGCNExtractor(BaseFeaturesExtractor):
    """
    支持单环境 rollout (batch=1) 和 PPO minibatch > 1
    使用整个 layout 的全局池化特征
    输出维度 = 128
    """
    def __init__(self, observation_space, hidden_dim=128, gcn_layers=2, device='cpu'):
        super().__init__(observation_space, features_dim=hidden_dim)

        self.hidden_dim = hidden_dim
        self.device = torch.device(device)

        self.gcn1 = GCNConv(4, hidden_dim)
        self.gcn2 = GCNConv(hidden_dim, hidden_dim)

    def forward(self, obs):
        """
        obs: dict of numpy arrays
        x:          [batch, N, 4]
        edge_index: [batch, 2, E]
        """
        graphs = []
        batch_size = obs["x"].shape[0]

        # ===== 构造 PyG Data =====
        for i in range(batch_size):
            x = torch.tensor(
                obs["x"][i],
                dtype=torch.float32,
                device=self.device
            )

            edge_index = torch.tensor(
                obs["edge_index"][i],
                dtype=torch.long,
                device=self.device
            )

            data = Data(x=x, edge_index=edge_index)
            graphs.append(data)

        # ===== Batch 合并 =====
        batch_graph = Batch.from_data_list(graphs)

        # ===== GCN 编码整个 layout =====
        h = F.relu(self.gcn1(batch_graph.x, batch_graph.edge_index))
        h = F.relu(self.gcn2(h, batch_graph.edge_index))

        # ===== 全局池化（替代 A 节点）=====
        out = global_mean_pool(h, batch_graph.batch)
        # shape: [batch, hidden_dim]
        return out




# ------------------------------------------------
#           PPO 回合统计（和你原来一样）
# ------------------------------------------------
class RolloutLoggerCallback(BaseCallback):
    def __init__(self, verbose=0):
        super().__init__(verbose)
        self.ep_rewards = []
        self.ep_lengths = []
        self.cur_reward = 0
        self.cur_length = 0

    def _on_step(self):
        reward = self.locals['rewards'][0]
        done = self.locals['dones'][0]
        self.cur_reward += reward
        self.cur_length += 1

        if done:
            self.ep_rewards.append(self.cur_reward)
            self.ep_lengths.append(self.cur_length)
            self.logger.record('rollout/ep_rew_mean', np.mean(self.ep_rewards[-100:]))
            self.logger.record('rollout/ep_len_mean', np.mean(self.ep_lengths[-100:]))
            self.cur_reward = 0
            self.cur_length = 0

        return True


# ------------------------------------------------
#           训练函数（单环境）
# ------------------------------------------------
def train_ppo_on_remote_single(host='127.0.0.1', port=8888,
                               total_timesteps=50_000,
                               log_dir='./harness_logs',
                               num_segments=30,
                               hidden_dim=128,
                               gcn_layers=2,
                               device='cuda'):

        device = torch.device(device if torch.cuda.is_available() else 'cpu')

        # -------- 单环境 --------
        env = RemoteHarnessEnvGCN(
            host=host,
            port=port,
            dataset_dir="./dataset",
            num_segments=num_segments,
            device=device
        )

        new_logger = configure(log_dir, ["stdout", "tensorboard"])

        policy_kwargs = dict(
            features_extractor_class=WireGCNExtractor,
            features_extractor_kwargs=dict(
                hidden_dim=hidden_dim, gcn_layers=gcn_layers, device=device
            ),
            net_arch=dict(pi=[256, 128], vf=[256, 128])
        )

        model = PPO(
            "MultiInputPolicy",
            env,
            verbose=1,

            learning_rate=3e-5,      # 可以先不动
            n_steps=512,             # ★ 核心修改
            batch_size=128,          # ★ 跟着缩
            n_epochs=10,

            gamma=0.99,              # ★ 降 horizon
            gae_lambda=0.995,          # ★ 稳定 advantage

            ent_coef=0.005,          # ★ 少一点探索
            vf_coef=0.5,

            tensorboard_log=log_dir,
            device=device,
            policy_kwargs=policy_kwargs
        )


        callback = RolloutLoggerCallback(verbose=1)
        model.set_logger(new_logger)
        model.learn(total_timesteps=total_timesteps, callback=callback)

        model.save(f"{log_dir}/final_model_50000_culidu_lisan_new")
        print("训练完成")


if __name__ == "__main__":
    train_ppo_on_remote_single()
