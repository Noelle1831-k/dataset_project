"""Integer score calculation, statistical rollups, and output rendering."""

from domain import clamp_score


def compute_median(values):
    """Median with integer midpoint for an even-sized sample."""
    ordered = sorted(values)
    size = len(ordered)
    middle = size // 2
    if size % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def score_components(heroes):
    """Return every integer component used by EVAL and RANK."""
    count = len(heroes)
    power_total = sum(hero.power for hero in heroes)
    synergy_total = sum(hero.synergy for hero in heroes)
    avg_power = power_total // count
    avg_synergy = synergy_total // count
    coverage = len({hero.role for hero in heroes})
    raw_score = (avg_power * 6 // 10 + avg_synergy * 2 // 10
                 + coverage * 300 + count * 100)
    return {
        "score": clamp_score(raw_score),
        "avg_power": avg_power,
        "avg_synergy": avg_synergy,
        "coverage": coverage,
        "median": compute_median([hero.power for hero in heroes]),
    }


def render_rank(ranked, total):
    """Format leaderboard rows followed by a stable terminator."""
    lines = []
    for row in ranked:
        lines.append(f"RANK rank={row['rank']} party={row['party_id']} "
                     f"score={row['score']}")
    lines.append(f"RANK END count={len(ranked)}")
    return lines
