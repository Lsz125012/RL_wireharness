# create_dataset.py
import json
import os
from wire_harness_generator import WireHarnessSegmentTreeGenerator

def create_dataset(num_layouts=200, save_dir="./dataset"):
    os.makedirs(save_dir, exist_ok=True)

    generator = WireHarnessSegmentTreeGenerator()

    for i in range(1, num_layouts + 1):
        layout = generator.generate()

        path = os.path.join(save_dir, f"layout_{i:03d}.json")
        with open(path, "w", encoding="utf-8") as f:
            json.dump(layout, f, indent=2)

        print(f"✔ saved {path}")

if __name__ == "__main__":
    create_dataset(num_layouts=1)
