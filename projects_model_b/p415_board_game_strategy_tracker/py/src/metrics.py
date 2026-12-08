"""Statistical rollups and canonical report formatting."""
from domain import ARCHETYPES


def median(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def render_report(registry):
    items = registry.values()
    count = len(items)
    total = sum(item.score for item in items)
    moves = sum(item.moves for item in items)
    if count == 0:
        return ["REPORT strategies=0 moves=0 total_score=0 avg_score=0 "
                "median_score=0 max_score=0 min_score=0"]
    scores = [item.score for item in items]
    lines = [f"REPORT strategies={count} moves={moves} total_score={total} "
             f"avg_score={total // count} median_score={median(scores)} "
             f"max_score={max(scores)} min_score={min(scores)}"]
    for archetype in ARCHETYPES:
        group = [item for item in items if item.archetype == archetype]
        if group:
            group_total = sum(item.score for item in group)
            group_moves = sum(item.moves for item in group)
            lines.append(f"ARCH {archetype} count={len(group)} moves={group_moves} "
                         f"score={group_total} avg={group_total // len(group)}")
    return lines
