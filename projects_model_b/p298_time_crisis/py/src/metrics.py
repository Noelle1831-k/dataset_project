"""Mission statistics, integer-safe rollups and leaderboard formatting."""
from domain import agent_line, rank_line
from lexer import LexError, read_int, require_keys
from search import sort_agents


def percentile_nearest_rank(values, percent):
    """Compute a non-interpolated percentile index over sorted values."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = max(1, (percent * len(ordered) + 99) // 100)
    return ordered[rank - 1]


def median_floor(values):
    """Return the integer median, averaging center values with floor division."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def score_rollup(values):
    """Aggregate count, total, mean, median and p90 for score values."""
    count = len(values)
    total = sum(values)
    return {
        "count": count,
        "total": total,
        "mean": total // count if count else 0,
        "median": median_floor(values),
        "p90": percentile_nearest_rank(values, 90),
    }


def mission_report(repository):
    """Build the mission-wide statistics line."""
    agents = repository.values()
    counts = repository.status_counts()
    scores = [agent["score"] for agent in agents]
    stats = score_rollup(scores)
    kills = sum(agent["kills"] for agent in agents)
    shots = sum(agent["shots"] for agent in agents)
    engagements = sum(agent["engagements"] for agent in agents)
    ammo = sum(agent["ammo"] for agent in agents)
    return (
        f"REPORT agents={len(agents)} active={counts['active']} "
        f"alert={counts['alert']} critical={counts['critical']} kills={kills} "
        f"shots={shots} engagements={engagements} score_total={stats['total']} "
        f"score_mean={stats['mean']} score_median={stats['median']} "
        f"score_p90={stats['p90']} ammo_total={ammo}"
    )


def leaderboard(repository, args):
    """Render top agents plus aggregate score statistics."""
    require_keys(args, {"limit"}, ())
    limit = read_int(args, "limit", 0, 100, required=False)
    shown_limit = 3 if limit is None else limit
    agents = repository.values()
    scores = [agent["score"] for agent in agents]
    stats = score_rollup(scores)
    ordered = sort_agents(agents, "score_desc")[:shown_limit]
    lines = [
        f"LEADERBOARD count={len(ordered)} total={len(agents)} "
        f"avg_score={stats['mean']} median_score={stats['median']} "
        f"p90={stats['p90']}"
    ]
    for index, agent in enumerate(ordered, start=1):
        lines.append(rank_line(index, agent))
    return lines


def report(repository, args):
    """Render either one agent detail record or the mission-wide report."""
    require_keys(args, {"id"}, ())
    agent_id = read_int(args, "id", 1, 999999, required=False)
    if agent_id is None:
        return [mission_report(repository)]
    agent = repository.get(agent_id)
    if agent is None:
        raise LookupError("NOT_FOUND")
    return [agent_line(agent)]


def validate_percent(percent):
    """Small guard retained for percentile callers outside this module."""
    if percent < 1 or percent > 100:
        raise LexError("BAD_ARG")
    return percent
