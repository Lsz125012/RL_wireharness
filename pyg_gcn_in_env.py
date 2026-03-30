# pyg_gcn_in_env.py
# Simple PyG-based GCN module used INSIDE the env to compute embeddings.
import torch
import torch.nn as nn
import torch.nn.functional as F
from torch_geometric.nn import GCNConv

class PyGWireGCN(nn.Module):
    def __init__(self, in_dim=4, hidden_dim=32, num_layers=2):
        super().__init__()
        self.layers = nn.ModuleList()
        if num_layers == 1:
            self.layers.append(GCNConv(in_dim, hidden_dim))
        else:
            self.layers.append(GCNConv(in_dim, hidden_dim))
            for _ in range(num_layers - 1):
                self.layers.append(GCNConv(hidden_dim, hidden_dim))

    def forward(self, x, edge_index):
        # x: [N, in_dim] (torch)
        # edge_index: [2, E] (torch.long)
        h = x
        for i, conv in enumerate(self.layers):
            h = conv(h, edge_index)
            if i != len(self.layers) - 1:
                h = F.relu(h)
        return h
