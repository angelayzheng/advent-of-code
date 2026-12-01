from pathlib import Path
from collections import Counter

file_path = Path(__file__).parent / "input.txt"

with open("input.txt", "r", encoding="utf-8") as file:
    numbers = [int(line.strip()) for line in file if line.strip()]

    prod = 1
    for num, _ in Counter(numbers).most_common()[:-4:-1]:
        prod *= num

    print(prod)
