"""Integer statistical rollups and canonical response rendering."""


def mean_value(values):
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_value(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def evaluate_metrics(entities):
    values = sorted(entity.power() for entity in entities)
    total = len(values)
    top = values[-1] if values else 0
    return {
        "total": total,
        "mean": mean_value(values),
        "median": median_value(values),
        "top": top,
    }


def render_filter(rows):
    lines = [f"OK FILTER count={len(rows)}"]
    for entity in rows:
        lines.append(
            f"ROW id={entity.ident} name={entity.name} terrain={entity.terrain} "
            f"power={entity.power()} troops={entity.troops} gold={entity.gold}"
        )
    return lines


def render_leaderboard(registry, rows):
    stats = evaluate_metrics(registry.active_entries())
    lines = [f"OK LEADERBOARD count={len(rows)}"]
    position = 1
    for entity in rows:
        lines.append(
            f"RANK pos={position} id={entity.ident} name={entity.name} "
            f"power={entity.power()} troops={entity.troops} gold={entity.gold}"
        )
        position += 1
    lines.append(
        f"SUMMARY total={stats['total']} mean_power={stats['mean']} "
        f"median_power={stats['median']} top_power={stats['top']}"
    )
    return lines
