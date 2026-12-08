"""Integer-only aggregate statistics and canonical record formatting."""
from typing import Dict, List
from domain import ErrorRecord, risk_band
from registry import Registry


def median(values: List[int]) -> int:
    """Lower-middle integer median for even-sized samples."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile(values: List[int], percent: int) -> int:
    """Nearest-rank percentile using non-negative integer arithmetic."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (percent * len(ordered) + 99) // 100 - 1
    if index < 0:
        index = 0
    if index >= len(ordered):
        index = len(ordered) - 1
    return ordered[index]


def compute(registry: Registry) -> Dict[str, int]:
    """Roll up counts, score distribution, and outlier policy."""
    records = registry.all()
    if not records:
        return {"total": 0, "open": 0, "resolved": 0, "projects": 0,
                "sum": 0, "mean": 0, "median": 0, "p90": 0, "max": 0,
                "outliers": 0, "tick": registry.tick}
    scores = [item.score(registry.tick) for item in records]
    total = len(records)
    score_sum = sum(scores)
    mean = score_sum // total
    open_count = 0
    resolved_count = 0
    for item in records:
        if item.status == "OPEN":
            open_count += 1
        else:
            resolved_count += 1
    threshold = mean + 1500
    outliers = 0
    for value in scores:
        if value >= threshold:
            outliers += 1
    return {"total": total, "open": open_count, "resolved": resolved_count,
            "projects": registry.project_total(), "sum": score_sum,
            "mean": mean, "median": median(scores),
            "p90": percentile(scores, 90), "max": max(scores),
            "outliers": outliers, "tick": registry.tick}


def format_report(stats: Dict[str, int]) -> List[str]:
    """Emit one stable ordered report line."""
    return ["REPORT total=%d open=%d resolved=%d projects=%d sum=%d mean=%d "
            "median=%d p90=%d max=%d outliers=%d tick=%d"
            % (stats["total"], stats["open"], stats["resolved"],
               stats["projects"], stats["sum"], stats["mean"],
               stats["median"], stats["p90"], stats["max"],
               stats["outliers"], stats["tick"])]


def format_record(record: ErrorRecord, tick: int) -> List[str]:
    """Render an inspected record including its deterministic risk band."""
    score = record.score(tick)
    return ["RECORD id=%s project=%s module=%s severity=%s status=%s "
            "occurrences=%d msg=%s created=%d updated=%d score=%d band=%s"
            % (record.error_id, record.project, record.module,
               record.severity, record.status, record.occurrences,
               record.message, record.created_tick, record.updated_tick,
               score, risk_band(score))]
