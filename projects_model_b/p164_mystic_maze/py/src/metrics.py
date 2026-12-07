"""Statistical rollups and canonical output formatters."""


def summarize(heroes):
    """Compute integer count/avg/lower-median/max score rollups."""
    count = len(heroes)
    scores = []
    total = 0
    best = 0
    for hero in heroes:
        total += hero.score
        scores.append(hero.score)
        if hero.score > best:
            best = hero.score
    if count == 0:
        return {"count": 0, "avg": 0, "median": 0, "max": 0}
    scores.sort()
    median = scores[(count - 1) // 2]
    return {"count": count, "avg": total // count, "median": median, "max": best}


def render_summary(stats):
    return (
        f"FILTER count={stats['count']} avg_score={stats['avg']} "
        f"median_score={stats['median']} max_score={stats['max']}"
    )


def render_hero(hero):
    return (
        f"HERO id={hero.hero_id} cell={hero.cell} hp={hero.hp} power={hero.power} "
        f"armor={hero.armor} kills={hero.kills} score={hero.score} status={hero.status}"
    )


def render_rank(index, hero):
    return f"RANK n={index} id={hero.hero_id} score={hero.score} kills={hero.kills}"
