import numpy as np
from stable_baselines3.common.callbacks import BaseCallback

class RolloutRewardLoggerCallback(BaseCallback):
    """
    在训练表格里显示 rollout 的平均奖励和平均长度
    """
    def __init__(self, verbose=1, dump_freq=1000):
        super().__init__(verbose)
        self.episode_rewards = []
        self.episode_lengths = []
        self.current_reward = 0.0
        self.current_length = 0
        self.dump_freq = dump_freq  # 每 N 步刷新到 logger

    def _on_step(self) -> bool:
        reward = self.locals['rewards'][0]
        done = self.locals['dones'][0]

        self.current_reward += reward
        self.current_length += 1

        if done:
            self.episode_rewards.append(self.current_reward)
            self.episode_lengths.append(self.current_length)
            self.current_reward = 0.0
            self.current_length = 0

        # 每 dump_freq 步把 rollout 数据记录到 logger
        if self.num_timesteps % self.dump_freq == 0 and len(self.episode_rewards) > 0:
            mean_rew = np.mean(self.episode_rewards)
            mean_len = np.mean(self.episode_lengths)
            self.logger.record("rollout/ep_rew_mean", mean_rew)
            self.logger.record("rollout/ep_len_mean", mean_len)
            self.logger.dump(step=self.num_timesteps)
            self.episode_rewards = []
            self.episode_lengths = []

        return True
