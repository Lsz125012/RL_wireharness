# import random
# import math

# class WireHarnessSegmentTreeGenerator:

#     def generate(self, num_segments=30):
#         segments = []

#         # ======================
#         # 1. 主干生成（类似 id=0-4）
#         # ======================
#         main_len = max(3, int(num_segments * 0.2))
#         parent = -1

#         for sid in range(main_len):
#             segments.append({
#                 "id": sid,
#                 "parent": parent,
#                 "angle": 0,
#                 "length": random.randint(400, 500)
#             })
#             parent = sid

#         # 可挂载节点列表
#         attachable = list(range(main_len))

#         # ======================
#         # 2. 分支生成
#         # ======================
#         next_id = main_len
#         remaining = num_segments - main_len

#         while next_id < num_segments:
#             parent = random.choice(attachable)
#             branch_len = random.randint(1, 3)

#             for _ in range(branch_len):
#                 if next_id >= num_segments:
#                     break

#                 segments.append({
#                     "id": next_id,
#                     "parent": parent,
#                     "angle": round(random.uniform(-60, 60), 2),
#                     "length": random.randint(200, 400)
#                 })

#                 attachable.append(next_id)
#                 parent = next_id
#                 next_id += 1

#         return {
#             "root": 0,
#             "segments": segments
#         }


import random
import math

class WireHarnessSegmentTreeGenerator:

    def generate(self, num_segments=30):
        segments = []
        depth_map = {}

        # ======================
        # 1. 主干生成（长度不衰减）
        # ======================
        main_len = max(3, int(num_segments * 0.2))
        parent = -1

        for sid in range(main_len):
            if parent == -1:
                depth = 0
            else:
                depth = depth_map[parent] + 1

            depth_map[sid] = depth

            # 主干不衰减，保持较长
            length = random.randint(400, 500)

            segments.append({
                "id": sid,
                "parent": parent,
                "angle": 0,
                "length": length
            })

            parent = sid

        attachable = list(range(main_len))

        # ======================
        # 2. 分支生成（按深度衰减）
        # ======================
        next_id = main_len

        while next_id < num_segments:
            parent = random.choice(attachable)
            branch_len = random.randint(1, 3)

            for _ in range(branch_len):
                if next_id >= num_segments:
                    break

                depth = depth_map[parent] + 1
                depth_map[next_id] = depth

                # 分支随深度衰减
                base_len = random.randint(400, 500)
                decay = 0.9 ** depth
                length = int(base_len * decay)

                segments.append({
                    "id": next_id,
                    "parent": parent,
                    "angle": round(random.uniform(-60, 60), 2),
                    "length": length
                })

                attachable.append(next_id)
                parent = next_id
                next_id += 1

        return {
            "root": 0,
            "segments": segments
        }




