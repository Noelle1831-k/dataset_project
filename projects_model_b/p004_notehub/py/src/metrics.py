"""Integer statistical rollups and grouped report formatting."""
import domain
import lexer


def score_stats(scores):
    """Compute count, floor mean, lower median, p90 and outlier totals."""
    ordered = sorted(scores)
    count = len(ordered)
    total = 0
    for value in ordered:
        total += value
    mean = total // count
    median = ordered[(count - 1) // 2]
    rank = (9 * count + 9) // 10
    p90 = ordered[rank - 1]
    outliers = 0
    for value in ordered:
        if value < 25 or value > 75:
            outliers += 1
    return {
        "count": count,
        "mean": mean,
        "median": median,
        "min": ordered[0],
        "max": ordered[-1],
        "p90": p90,
        "outliers": outliers,
    }


def report(registry, fields):
    """Group notes by one categorical field and emit ascending keys."""
    if not lexer.check_keys(fields, {"group"}):
        return {"ok": False, "code": "ARG"}
    group = fields.get("group", "lang")
    if group not in ("lang", "topic", "status"):
        return {"ok": False, "code": "ARG"}
    buckets = {}
    for note in registry.all_notes():
        key = getattr(note, group)
        if key not in buckets:
            buckets[key] = []
        buckets[key].append(note)
    lines = []
    for key in sorted(buckets):
        notes = buckets[key]
        stats = score_stats([note.score for note in notes])
        active = sum(1 for note in notes if note.status == "active")
        archived = sum(1 for note in notes if note.status == "archived")
        lines.append(
            f"GROUP key={key} count={stats['count']} mean={stats['mean']} "
            f"median={stats['median']} min={stats['min']} max={stats['max']} "
            f"p90={stats['p90']} active={active} archived={archived} "
            f"outliers={stats['outliers']}"
        )
    if not lines:
        lines.append("RESULT groups=0")
    return {"ok": True, "lines": lines}
