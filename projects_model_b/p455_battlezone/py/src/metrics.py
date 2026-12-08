"""Integer statistical rollups and canonical output formatting."""


def median(values):
    """Return the lower median, or zero for an empty sample."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def collect_stats(repo):
    """Compute arena totals from living and historical tanks."""
    living = repo.alive()
    total_kills = sum(tank.kills for tank in repo.all())
    total_shots = sum(tank.shots for tank in repo.all())
    hp_values = [tank.hp for tank in living]
    hp_sum = sum(hp_values)
    score_values = [tank.score for tank in repo.all()]
    return {
        "total": repo.count(),
        "alive": len(living),
        "kills": total_kills,
        "shots": total_shots,
        "hp_sum": hp_sum,
        "hp_mean": hp_sum // len(living) if living else 0,
        "hp_median": median(hp_values),
        "score_sum": sum(score_values),
        "score_max": max(score_values) if score_values else 0,
    }


def summary_lines(repo):
    """Render arena identity and one compact metrics row."""
    stats = collect_stats(repo)
    return [
        "ARENA size=%d turn=%d total=%d alive=%d" %
        (repo.size, repo.turn, stats["total"], stats["alive"]),
        "STATS kills=%d shots=%d hp_sum=%d hp_mean=%d hp_median=%d score_sum=%d score_max=%d" %
        (stats["kills"], stats["shots"], stats["hp_sum"], stats["hp_mean"],
         stats["hp_median"], stats["score_sum"], stats["score_max"]),
    ]


def ranking_lines(rows):
    """Render ranked tank rows with one-based positions."""
    lines = []
    for index, tank in enumerate(rows, start=1):
        lines.append("RANK rank=%d id=%s kills=%d score=%d hp=%d" %
                     (index, tank.ident, tank.kills, tank.score, tank.hp))
    return lines
