
import random
import shutil
from pathlib import Path


def generate_vectors(points_count: int, max_size: int, filename: int):
    with open(filename, "w", buffering=1 << 20) as f:
        for i in range(points_count):    
            x = random.randrange(1, max_size)
            y = random.randrange(1, max_size)
            f.write(f"{x} {y}\n")

if __name__ == "__main__":
    points_count = [1, 10, 100000, 1000000, 10000000, 50000000]
    max_size = [10, 1000, 10000, 50000, 65000]

    

    folder_path = Path("tests/data")

    if folder_path.exists():
        shutil.rmtree(folder_path)

    folder_path.mkdir(parents=True, exist_ok=True)

    for pc in points_count:
        for mx_s in max_size:
            generate_vectors(pc, mx_s, f"tests/data/data_{pc}_{mx_s}.txt")