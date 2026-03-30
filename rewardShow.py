from tensorboard.backend.event_processing import event_accumulator
import matplotlib.pyplot as plt
import os

# ====== 自动查找包含 rollout/ep_rew_mean 的日志文件 ======
log_dir = r"harness_logs"
found_file = None
found_tag = "rollout/ep_rew_mean"

print("正在查找包含", found_tag, "的日志文件...")

# 遍历日志目录中的所有文件
for filename in os.listdir(log_dir):
    file_path = os.path.join(log_dir, filename)
    # 检查是否是文件（不是目录）
    if os.path.isfile(file_path):
        try:
            ea = event_accumulator.EventAccumulator(file_path)
            ea.Reload()
            # 检查是否包含目标标签
            if found_tag in ea.Tags()["scalars"]:
                found_file = file_path
                print("找到日志文件:", found_file)
                break
        except Exception as e:
            # 跳过无法读取的文件
            pass

if not found_file:
    # 如果没有找到包含目标标签的文件，列出所有可用的标签
    print("没有找到包含", found_tag, "的日志文件。")
    print("以下是所有日志文件中的标签:")
    for filename in os.listdir(log_dir):
        file_path = os.path.join(log_dir, filename)
        if os.path.isfile(file_path):
            try:
                ea = event_accumulator.EventAccumulator(file_path)
                ea.Reload()
                tags = ea.Tags()["scalars"]
                if tags:
                    print(f"文件 {filename} 中的标签:")
                    for tag in tags:
                        print(f"  - {tag}")
            except Exception as e:
                pass
    raise ValueError(f"没有找到包含 {found_tag} 的日志文件")

# 使用找到的日志文件
print("使用日志文件:", found_file)

tag = found_tag
# ====== 读取 TensorBoard 数据 ======
ea = event_accumulator.EventAccumulator(found_file)
ea.Reload()

events = ea.Scalars(tag)

steps = [e.step for e in events]
values = [e.value for e in events]

# ====== 画图并保存 ======
plt.figure(figsize=(8,5))
plt.plot(steps, values)
plt.xlabel("Timesteps")
plt.ylabel("Mean Episode Reward")
plt.title("Reward Curve")
plt.grid(True)

plt.savefig("reward_curve.png", dpi=300)
plt.close()

print("reward_curve.png 已保存！")
# from tensorboard.backend.event_processing import event_accumulator

# event_file = r"harness_logs\events.out.tfevents.1764037771.DESKTOP-E0JCOVL.25700.0"

# ea = event_accumulator.EventAccumulator(event_file)
# ea.Reload()

# print("Scalars:")
# for tag in ea.Tags()["scalars"]:
#     print("  ", tag)
