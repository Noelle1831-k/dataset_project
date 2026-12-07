"""Statistical rollups and canonical report formatting."""
from typing import Dict, Iterable, List

from domain import STYLES, Ninja
from lexer import decode_choice, require_pairs
from registry import Registry


def mean(values: Iterable[int]) -> int:
    items = list(values)
    return sum(items) // len(items) if items else 0


def median(values: Iterable[int]) -> int:
    ordered = sorted(values)
    count = len(ordered)
    if count == 0:
        return 0
    if count % 2 == 1:
        return ordered[count // 2]
    return (ordered[count // 2 - 1] + ordered[count // 2]) // 2


def percentile90(values: Iterable[int]) -> int:
    ordered = sorted(values)
    count = len(ordered)
    if count == 0:
        return 0
    return ordered[min(count - 1, count * 9 // 10)]


def summarize(ninjas: List[Ninja]) -> Dict[str, int]:
    hps = [n.hp for n in ninjas]
    return {"count": len(ninjas), "mean_hp": mean(hps), "median_hp": median(hps),
            "p90_hp": percentile90(hps),
            "max_hp": max(hps) if hps else 0, "min_hp": min(hps) if hps else 0,
            "total_wins": sum(n.wins for n in ninjas)}


def render_report(stats: Dict[str, int]) -> str:
    return ("REPORT count=%d mean_hp=%d median_hp=%d p90_hp=%d max_hp=%d min_hp=%d total_wins=%d" %
            (stats["count"], stats["mean_hp"], stats["median_hp"], stats["p90_hp"],
             stats["max_hp"], stats["min_hp"], stats["total_wins"]))


class MetricsCalculator:
    """Report command facade around the pure rollup helpers."""

    def report(self, registry: Registry, tokens: Dict[str, str]) -> List[str]:
        require_pairs(tokens, ("style",), ())
        style = decode_choice(tokens["style"], STYLES) if "style" in tokens else None
        ninjas = [n for n in registry.all() if style is None or n.style == style]
        return [render_report(summarize(ninjas))]
