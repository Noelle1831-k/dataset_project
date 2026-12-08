"""Integer-only statistical rollups and report formatters."""


def median(values):
    """Return a floor-valued median, including lower-middle for even counts."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile(values, percent):
    """Return a nearest-rank percentile using non-negative integer math."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (len(ordered) * percent + 99) // 100 - 1
    index = max(0, min(index, len(ordered) - 1))
    return ordered[index]


def build_report(state, registry, journal):
    """Return report lines, or a compact error pair when no run exists."""
    if not state.initialized:
        return False, "NOT_INIT", []
    hps = [enemy.hp for enemy in registry.enemies]
    best_bounty = 0
    for enemy in registry.enemies:
        if enemy.bounty > best_bounty:
            best_bounty = enemy.bounty
    mean_hp = sum(hps) // len(hps) if hps else 0
    lines = [
        "OK REPORT",
        f"RUN turns={state.turn} kills={state.kills} moves={state.moves} upgrades={state.upgrades} rollbacks={journal.rollbacks} depth={journal.depth()}",
        f"COMBAT hp={state.hp}/{state.max_hp} ammo={state.ammo} score={state.score} damage={state.damage_dealt} upgrades={state.damage_level}/{state.armor_level}/{state.mag_level}",
        f"ENEMIES total={registry.count()} alive={registry.count('alive')} dead={registry.count('dead')} hp_sum={registry.hp_total()} hp_mean={mean_hp} hp_median={median(hps)} hp_p90={percentile(hps, 90)}",
        f"SCORE value={state.score} best_bounty={best_bounty}",
    ]
    return True, "", lines
