"""Canonical state, score and leaderboard output formatters."""
import domain
import search


def mean_score(rows):
    """Integer mean score for a non-empty active population."""
    if not rows:
        return 0
    total = 0
    for k in rows:
        total += domain.score(k)
    return total // len(rows)


def format_status(k):
    """Render one canonical kingdom state line."""
    return ("KINGDOM id=%s name=%s terrain=%s farm=%d mine=%d barracks=%d "
            "walls=%d grain=%d gold=%d troops=%d morale=%d wins=%d losses=%d "
            "status=%s score=%d") % (
        k.kid, k.name, k.terrain, k.farm, k.mine, k.barracks, k.walls,
        k.grain, k.gold, k.troops, k.morale, k.wins, k.losses,
        k.status, domain.score(k))


def format_report(reg, sort, limit):
    """Render a compact ranked report including the active mean score."""
    count, rows = search.leaderboard(reg, sort, limit)
    lines = ["REPORT count=%d sort=%s limit=%d mean=%d" % (
        count, sort, limit, mean_score(rows))]
    for index, k in enumerate(rows, 1):
        lines.append("RANK rank=%d id=%s score=%d troops=%d" % (
            index, k.kid, domain.score(k), k.troops))
    return lines
