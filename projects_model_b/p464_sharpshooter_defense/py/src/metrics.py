"""Statistical rollups and stable text formatters for battle reports."""


def score_rows(registry):
    """Return defender scores sorted ascending for order statistics."""
    return sorted(sniper.score for sniper in registry.snipers.values())


def median_value(values):
    """Compute a floor integer median for odd or even populations."""
    count = len(values)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def percentile90(values):
    """Compute the nearest-rank 90th percentile without interpolation."""
    count = len(values)
    if count == 0:
        return 0
    rank = (90 * count + 99) // 100
    return values[rank - 1]


def build_summary(registry):
    """Assemble exact integer squad, wave and accuracy statistics."""
    scores = score_rows(registry)
    mean = sum(scores) // len(scores) if scores else 0
    outliers = sum(1 for value in scores if value > 2 * mean)
    shots = sum(sniper.shots for sniper in registry.snipers.values())
    kills = sum(sniper.kills for sniper in registry.snipers.values())
    return {
        "base_hp": registry.base_hp,
        "ticks": registry.ticks,
        "snipers": len(registry.snipers),
        "enemies_active": len(registry.active_enemies()),
        "eliminated": registry.eliminated,
        "breached": registry.breached,
        "shots": shots,
        "kills": kills,
        "mean_score": mean,
        "median_score": median_value(scores),
        "p90_score": percentile90(scores),
        "outliers": outliers,
    }


def format_summary(fields):
    """Render a fixed-order key=value summary line."""
    order = ("base_hp", "ticks", "snipers", "enemies_active", "eliminated",
             "breached", "shots", "kills", "mean_score", "median_score",
             "p90_score", "outliers")
    body = " ".join(f"{key}={fields[key]}" for key in order)
    return f"REPORT SUMMARY {body}"


def format_sniper_rows(rows):
    """Render filtered defenders as compact colon-delimited records."""
    body = ",".join(
        f"S:{row.ident}:{row.lane}:{row.score}:{row.kills}:{row.ammo}"
        for row in rows
    )
    return f"entries=[{body}]"


def format_enemy_rows(rows):
    """Render live intruders with hp and lane progress."""
    body = ",".join(
        f"E:{row.ident}:{row.lane}:{row.hp}:{row.progress}" for row in rows
    )
    return f"entries=[{body}]"


def format_rank(rows):
    """Render leaderboard rows with score and kill tie-break data."""
    body = ",".join(f"{row.ident}:{row.score}:{row.kills}" for row in rows)
    return f"entries=[{body}]"
