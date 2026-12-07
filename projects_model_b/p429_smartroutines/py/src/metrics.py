"""Integer-only statistical rollups and canonical line formatters."""

from lexer import MAX_SCORE

from search import focus_muscle


def average(values):
    """Floor mean; empty input is defined as zero."""
    total = 0
    for value in values:
        total += value
    if not values:
        return 0
    return total // len(values)


def median(values):
    """Middle value, or floor mean of the two middles."""
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    mid = size // 2
    if size % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def best(values):
    return max(values) if values else 0


def summarize(registry, uid):
    """Build the integer REPORT payload for one user."""
    profile = registry.get_profile(uid)
    logs = registry.user_logs(uid)
    scores = [entry.score for entry in logs]
    minutes = 0
    for entry in logs:
        minutes += entry.minutes
    denom = profile.minutes * max(1, len(logs))
    adherence = (minutes * 100) // denom
    if adherence > 100:
        adherence = 100
    return {
        "uid": uid,
        "logs": len(logs),
        "minutes": minutes,
        "avg": average(scores),
        "median": median(scores),
        "best": best(scores),
        "adherence": adherence,
        "focus": focus_muscle(registry, uid),
    }


def render_report(row):
    return ("OK REPORT uid=%s logs=%d minutes=%d avg=%d median=%d best=%d "
            "adherence=%d focus=%s" % (row["uid"], row["logs"], row["minutes"],
                                       row["avg"], row["median"], row["best"],
                                       row["adherence"], row["focus"]))


def render_filter(rows):
    lines = ["OK FILTER count=%d" % len(rows)]
    for ex in rows:
        lines.append("EX %s %s %s %d %d %s" % (ex.ex_id, ex.name, ex.muscle,
                                               ex.minutes, ex.intensity,
                                               ex.equip))
    return lines


def render_leaderboard(k, rows):
    lines = ["OK LEADERBOARD count=%d" % len(rows)]
    rank = 1
    for row in rows:
        lines.append("LB %d %s score=%d minutes=%d logs=%d"
                     % (rank, row[0], row[1], row[2], row[3]))
        rank += 1
    return lines


def score_for(minutes, effort, planned):
    """Session score capped by MAX_SCORE; planned zero yields zero."""
    if planned <= 0:
        return 0
    raw = (minutes * effort * 100) // planned
    return raw if raw < MAX_SCORE else MAX_SCORE
