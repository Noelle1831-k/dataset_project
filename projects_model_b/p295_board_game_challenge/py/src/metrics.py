"""Statistical rollups and canonical output formatting."""
try:
    from .domain import stars_for
except ImportError:
    from domain import stars_for

def score_line(challenge):
    return ("SCORE id={} status={} score={} weight={} weighted={} progress={} stars={}"
            .format(challenge.cid, challenge.status, challenge.score, challenge.weight(),
                    challenge.weighted(), challenge.progress(), stars_for(challenge)))

def query_lines(rows):
    lines = ["QUERY count={}".format(len(rows))]
    for index, challenge in enumerate(rows, 1):
        lines.append("RANK {} id={} weighted={} score={} status={}".format(
            index, challenge.cid, challenge.weighted(), challenge.score, challenge.status))
    return lines

def compute_stats(registry):
    items = registry.all()
    values = sorted(item.weighted() for item in items)
    counts = registry.counts()
    total = len(values)
    mean = sum(values) // total if total else 0
    if not values:
        median = 0
        p90 = 0
        best = "none"
    else:
        middle = total // 2
        median = values[middle] if total % 2 else (values[middle - 1] + values[middle]) // 2
        rank = (9 * total + 9) // 10
        p90 = values[rank - 1]
        winner = sorted(items, key=lambda item: (-item.weighted(), item.moves, item.cid))[0]
        best = winner.cid
    return ("STATS total={} active={} completed={} failed={} mean={} median={} p90={} best={}"
            .format(total, counts["active"], counts["completed"], counts["failed"],
                    mean, median, p90, best))
