"""Integer statistical rollups and canonical output formatting."""


def mean(values):
    """Return a non-negative integer floor mean, or zero for no values."""
    total = 0
    for value in values:
        total += value
    if not values:
        return 0
    return total // len(values)


def median(values):
    """Return the integer median, averaging the middle pair by floor."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile(values, percent):
    """Return the inclusive nearest-rank percentile."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (percent * len(ordered) + 99) // 100
    index = max(0, min(len(ordered) - 1, rank - 1))
    return ordered[index]


def summarize(entities):
    """Compute registry-independent statistical fields."""
    scores = [entity.score() for entity in entities]
    hit_points = [entity.hp for entity in entities]
    return {
        "count": len(entities),
        "up": sum(1 for entity in entities if entity.status == "up"),
        "mean_hp": mean(hit_points),
        "median_score": median(scores),
        "p90_score": percentile(scores, 90),
    }


def render_combatant(entity):
    """Format one stable, parseable combatant row."""
    return (f"C {entity.ident} name={entity.name} role={entity.role} "
            f"hp={entity.hp} ammo={entity.ammo} acc={entity.acc} "
            f"bounty={entity.bounty} kills={entity.kills} "
            f"status={entity.status} score={entity.score()}")


def render_filter(entities):
    """Format filtered rows with an aggregate metric header."""
    stats = summarize(entities)
    lines = [f"FILTER count={stats['count']} up={stats['up']} "
             f"mean_hp={stats['mean_hp']} median_score={stats['median_score']}"]
    lines.extend(render_combatant(entity) for entity in entities)
    return lines


def render_leaderboard(metric, entities):
    """Format a ranked board with the chosen integer metric value."""
    lines = [f"LEADERBOARD metric={metric} count={len(entities)}"]
    for index, entity in enumerate(entities, 1):
        if metric == "accuracy":
            value = entity.acc
        elif metric == "hp":
            value = entity.hp
        elif metric == "bounty":
            value = entity.bounty
        elif metric == "kills":
            value = entity.kills
        else:
            value = entity.score()
        lines.append(f"RANK {index} id={entity.ident} value={value} "
                     f"score={entity.score()}")
    return lines
