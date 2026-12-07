"""Integer statistical rollups and canonical report formatting."""

from typing import Dict, List

from domain import TIERS
from registry import Registry


def summarize(registry: Registry) -> Dict[str, object]:
    """Compute count, mean, median, extrema, p90, alerts and tier totals."""
    quests = registry.quests()
    scores = sorted(quest.score() for quest in quests)
    count = len(scores)
    total = sum(scores)
    average = total // count if count else 0
    minimum = scores[0] if count else 0
    maximum = scores[-1] if count else 0
    if count == 0:
        median = 0
        p90 = 0
    elif count % 2 == 1:
        median = scores[count // 2]
        rank = max(1, (9 * count + 9) // 10)
        p90 = scores[min(count - 1, rank - 1)]
    else:
        median = (scores[count // 2 - 1] + scores[count // 2]) // 2
        rank = max(1, (9 * count + 9) // 10)
        p90 = scores[min(count - 1, rank - 1)]
    alerts = sum(1 for score in scores if score >= 4500)
    outliers = sum(1 for score in scores if score > average * 2)
    return {"count": count, "avg": average, "min": minimum, "max": maximum,
            "median": median, "p90": p90, "alerts": alerts,
            "outliers": outliers, "tiers": registry.tier_counts()}


def format_report(summary: Dict[str, object]) -> str:
    """Render a single-line report with canonical tier ordering."""
    counts: List[int] = summary["tiers"]
    tier_text = ",".join(f"{name}:{counts[index]}" for index, name in enumerate(TIERS))
    return (f"REPORT total={summary['count']} avg={summary['avg']} "
            f"min={summary['min']} max={summary['max']} median={summary['median']} "
            f"p90={summary['p90']} alerts={summary['alerts']} "
            f"outliers={summary['outliers']} tiers={tier_text}")
