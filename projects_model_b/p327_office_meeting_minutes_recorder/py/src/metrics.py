"""Integer statistical rollups and report formatting."""

from typing import Dict, List, Optional

from domain import MeetingRecord


def mean_floor(values: List[int]) -> int:
    """Arithmetic mean using non-negative integer floor division."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_int(values: List[int]) -> int:
    """Lower-middle median for even samples, exact for odd samples."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile_nearest_rank(values: List[int], percentile: int) -> int:
    """Nearest-rank percentile with a one-based ceiling index."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (percentile * len(ordered) + 99) // 100
    if rank < 1:
        rank = 1
    if rank > len(ordered):
        rank = len(ordered)
    return ordered[rank - 1]


def summarize(records: List[MeetingRecord]) -> Dict[str, int]:
    """Compute all report counters from a selected record set."""
    count = len(records)
    durations = [record.duration for record in records]
    scores = [record.score() for record in records]
    return {
        "count": count,
        "total_duration": sum(durations),
        "avg_duration": mean_floor(durations),
        "median_duration": median_int(durations),
        "p90_duration": percentile_nearest_rank(durations, 90),
        "actions": sum(record.actions for record in records),
        "decisions": sum(record.decisions for record in records),
        "avg_score": mean_floor(scores),
    }


def best_record(records: List[MeetingRecord]) -> Optional[MeetingRecord]:
    """Highest effectiveness score, id ascending on ties."""
    if not records:
        return None
    return sorted(records, key=lambda rec: (-rec.score(), rec.id))[0]


def render_report(records: List[MeetingRecord]) -> List[str]:
    """Render the canonical multi-line report."""
    stats = summarize(records)
    if stats["count"] == 0:
        return ["OK REPORT count=0"]
    lines = [
        "OK REPORT count={count} total_duration={total_duration} "
        "avg_duration={avg_duration} median_duration={median_duration} "
        "p90_duration={p90_duration} actions={actions} decisions={decisions} "
        "avg_score={avg_score}".format(**stats)
    ]
    best = best_record(records)
    if best is not None:
        lines.append(f"TOP id={best.id} score={best.score()}")
    return lines
