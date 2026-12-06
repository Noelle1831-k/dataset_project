"""Aggregate statistics and grade tallies for stored reviews."""

from models import avg_millis, fmt2


def _find_extremes(entries):
    best = None
    worst = None
    for eid in sorted(entries):
        ent = entries[eid]
        millis = ent.report.millis
        if best is None or millis > best[1] or (millis == best[1] and eid < best[0]):
            best = (eid, millis)
        if worst is None or millis < worst[1] or (millis == worst[1] and eid < worst[0]):
            worst = (eid, millis)
    return best, worst


def summarize(entries):
    if not entries:
        return None
    count = len(entries)
    letters = {"A": 0, "B": 0, "C": 0, "D": 0, "F": 0}
    total = 0
    for eid in sorted(entries):
        ent = entries[eid]
        total += ent.report.millis
        letters[ent.report.grade] += 1
    best, worst = _find_extremes(entries)
    average = avg_millis(total, count)
    tally = "/".join(str(letters[letter]) for letter in ("A", "B", "C", "D", "F"))
    return {
        "count": count,
        "best": best[0],
        "worst": worst[0],
        "average": average,
        "tally": tally,
    }


def stats_lines(entries):
    summary = summarize(entries)
    if summary is None:
        return None
    return [
        f"STATS entries={summary['count']} best={summary['best']} "
        f"worst={summary['worst']} avg={fmt2(summary['average'])} "
        f"letters={summary['tally']}"
    ]
