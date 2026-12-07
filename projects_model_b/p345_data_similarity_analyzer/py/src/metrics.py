"""Integer similarity formulas and score rollups."""
import math
from domain import intersection_size

SCALE = 10000

def jaccard(left, right):
    """Jaccard similarity in basis points (floor division)."""
    inter = intersection_size(left, right)
    union = left.size() + right.size() - inter
    if union == 0:
        return SCALE
    return (inter * SCALE) // union

def cosine(left, right):
    """Binary-vector cosine in basis points using integer square root."""
    inter = intersection_size(left, right)
    numerator = SCALE * SCALE * inter * inter
    denominator = left.size() * right.size()
    if denominator == 0 or inter == 0:
        return 0
    return math.isqrt(numerator // denominator)

def similarity(left, right, metric):
    return cosine(left, right) if metric == "cosine" else jaccard(left, right)

def summarize(scores):
    """Return count, mean, median, p90, and low-outlier count."""
    ordered = sorted(scores)
    count = len(ordered)
    if count == 0:
        return {"count": 0, "mean": 0, "median": 0, "p90": 0, "outliers": 0}
    total = 0
    for value in ordered:
        total += value
    mean = total // count
    if count % 2 == 1:
        median = ordered[count // 2]
    else:
        median = (ordered[count // 2 - 1] + ordered[count // 2]) // 2
    rank = (90 * count + 99) // 100
    p90 = ordered[rank - 1]
    outliers = 0
    for value in ordered:
        if value + 2000 < mean:
            outliers += 1
    return {"count": count, "mean": mean, "median": median,
            "p90": p90, "outliers": outliers}
