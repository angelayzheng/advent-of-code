from pathlib import Path
from collections import Counter

file_path = Path(__file__).parent / "input.txt"

with open("input.txt", "r", encoding="utf-8") as file:
    numbers = [int(line.strip()) for line in file if line.strip()]

    nums = Counter(numbers).most_common(3)
    prod = 1

    for num, _ in nums:
        prod *= num

    print(prod)
