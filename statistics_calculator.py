from collections import Counter
from typing import List

class StatisticsCalculator:
    def __init__(self, data: List[int]) -> None:
        self.data = list(data)

    def mean(self) -> float:
        if not self.data:
            return 0.0
        return sum(self.data) / len(self.data)

    def median(self) -> float:
        if not self.data:
            return 0.0
        s = sorted(self.data)
        n = len(s)
        mid = n // 2
        if n % 2 == 1:
            return float(s[mid])
        return (s[mid-1] + s[mid]) / 2.0

    def mode(self) -> List[int]:
        if not self.data:
            return []
        counts = Counter(self.data)
        max_freq = max(counts.values())
        return [k for k, v in counts.items() if v == max_freq]

if __name__ == "__main__":
    import sys
    if len(sys.argv) < 2:
        print(f"Usage: {sys.argv[0]} <list of integers>")
        sys.exit(0)
    data = list(map(int, sys.argv[1:]))
    calc = StatisticsCalculator(data)
    print("Input:", *data)
    print("Mean:", f"{calc.mean():.3f}")
    print("Median:", f"{calc.median():.3f}")
    print("Mode(s):", *calc.mode())
