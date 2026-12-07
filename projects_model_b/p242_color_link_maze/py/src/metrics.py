"""Integer-safe scoring, rollups and protocol formatting."""
from typing import List

from registry import Registry


def evaluate(registry: Registry) -> dict:
    """Compute link points, component growth and completeness bonuses."""
    groups = registry.components()
    counts = registry.color_counts()
    complete = 0
    growth = 0
    for group in groups:
        size = len(group["members"])
        growth += size - 1
        if size >= 2 and counts.get(group["color"], 0) == size:
            complete += 1
    score = len(registry.links) * 10 + growth * 5 + complete * 25
    return {"blocks": len(registry.blocks), "links": len(registry.links),
            "groups": len(groups), "complete": complete, "score": score}


def rollup(registry: Registry) -> dict:
    """Compute degree sum, mean in basis points, lower median and outliers."""
    degrees = registry.degrees()
    values = sorted(degrees.values())
    total = sum(values)
    count = len(values)
    mean_bp = (total * 10000) // count if count else 0
    median = values[(count - 1) // 2] if count else 0
    outlier = sum(1 for value in values if value * 10000 > mean_bp * 2)
    return {"blocks": count, "links": len(registry.links), "degree_sum": total,
            "mean_bp": mean_bp, "median": median,
            "max": values[-1] if values else 0,
            "colors": len(registry.color_counts()),
            "groups": len(registry.components()), "outliers": outlier}


def render_eval(data: dict) -> List[str]:
    """Format an evaluation aggregate as one canonical line."""
    return ["OK EVAL blocks=%d links=%d groups=%d complete=%d score=%d" % (
        data["blocks"], data["links"], data["groups"], data["complete"], data["score"])]


def render_stats(data: dict) -> List[str]:
    """Format a deterministic statistics rollup."""
    return ["OK QUERY STATS blocks=%d links=%d degree_sum=%d mean_bp=%d median=%d max=%d colors=%d groups=%d outliers=%d" % (
        data["blocks"], data["links"], data["degree_sum"], data["mean_bp"],
        data["median"], data["max"], data["colors"], data["groups"],
        data["outliers"])]
