"""Integer statistical rollups and report formatting."""


def mean(values):
    """Non-negative floor mean, zero for an empty sample."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median(values):
    """Middle value, or the floor mean of the two middles."""
    if not values:
        return 0
    ordered = sorted(values)
    count = len(ordered)
    if count % 2 == 1:
        return ordered[count // 2]
    return (ordered[count // 2 - 1] + ordered[count // 2]) // 2


def p90(values):
    """Element at integer index ceil(9*n/10)-1 of the ascending sample."""
    if not values:
        return 0
    ordered = sorted(values)
    count = len(ordered)
    index = (9 * count + 9) // 10 - 1
    if index < 0:
        index = 0
    if index >= count:
        index = count - 1
    return ordered[index]


def hp_profile(registry):
    """(mean, median, p90) over current hp of standing enemies."""
    values = [enemy["hp"] for enemy in registry.alive()]
    return mean(values), median(values), p90(values)


def render_report(state, registry, ranked):
    """Assemble the REPORT, STATS and TOP lines."""
    hp_mean, hp_median, hp_p90 = hp_profile(registry)
    header = "REPORT score=%d kills=%d turn=%d alive=%d total=%d weapon=%s level=%d"
    lines = [header % (state["score"], state["kills"], state["turn"],
                       registry.alive_count(), registry.size(),
                       state["weapon"], state["level"]),
             "STATS hp_mean=%d hp_median=%d hp_p90=%d" % (hp_mean, hp_median, hp_p90)]
    rank = 1
    for enemy in ranked:
        lines.append("TOP rank=%d id=%d dmg=%d" % (rank, enemy["id"], enemy["damage"]))
        rank += 1
    return lines
