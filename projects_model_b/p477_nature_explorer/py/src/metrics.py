"""Integer statistical rollups and canonical output formatting."""

from domain import RARE_RARITY


def median_conf(values):
    """Middle confidence (floor of the two middles for an even count)."""
    ordered = sorted(values)
    size = len(ordered)
    if size == 0:
        return 0
    if size % 2 == 1:
        return ordered[size // 2]
    return (ordered[size // 2 - 1] + ordered[size // 2]) // 2


def percentile90_conf(values):
    """Value at index ceil(9 * n / 10) - 1, clamped into range."""
    ordered = sorted(values)
    size = len(ordered)
    if size == 0:
        return 0
    index = (9 * size + 9) // 10 - 1
    if index < 0:
        index = 0
    if index > size - 1:
        index = size - 1
    return ordered[index]


def summarize(registry, observations):
    """Aggregate counts, confidence statistics and the leading habitat."""
    total = len(observations)
    units = 0
    points = 0
    conf_sum = 0
    rare = 0
    species_ids = set()
    habitats = {}
    for observation in observations:
        units += observation.count
        points += observation.points
        conf_sum += observation.conf
        species = registry.get_species(observation.sid)
        if species is None:
            continue
        species_ids.add(species.sid)
        if species.rarity >= RARE_RARITY:
            rare += 1
        habitats[species.habitat] = habitats.get(species.habitat, 0) + 1
    mean_bp = (conf_sum * 100) // total if total > 0 else 0
    top_habitat = "none"
    if habitats:
        ranked = sorted(habitats.items(), key=lambda item: (-item[1], item[0]))
        top_habitat = ranked[0][0]
    return {"species": len(species_ids), "observations": total, "units": units,
            "points": points, "mean_conf_bp": mean_bp,
            "median_conf": median_conf([o.conf for o in observations]),
            "p90_conf": percentile90_conf([o.conf for o in observations]),
            "rare_obs": rare, "top_habitat": top_habitat}


def render_report(summary):
    """One canonical REPORT line with a fixed key order."""
    keys = ("species", "observations", "units", "points", "mean_conf_bp",
            "median_conf", "p90_conf", "rare_obs", "top_habitat")
    parts = ["OK", "REPORT"]
    for key in keys:
        parts.append("%s=%s" % (key, summary[key]))
    return " ".join(parts)


def render_leaderboard(rows):
    """Header plus one RANK line per aggregated species."""
    lines = ["OK LEADERBOARD count=%d" % len(rows)]
    position = 1
    for row in rows:
        lines.append("RANK pos=%d sid=%s name=%s points=%d observations=%d"
                     % (position, row["sid"], row["name"], row["points"],
                        row["observations"]))
        position += 1
    return lines
