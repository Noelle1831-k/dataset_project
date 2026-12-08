"""Statistical rollups and canonical report output formatting."""

import domain


def mean_of(values):
    """Integer floor mean, zero for an empty sample."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_of(values):
    """Integer floor median of a sample, zero for an empty sample."""
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    if size % 2 == 1:
        return ordered[size // 2]
    pair_sum = ordered[size // 2 - 1] + ordered[size // 2]
    return pair_sum // 2


def top_item(inventory):
    """Highest-quantity item with an ascending name tie-break."""
    best = None
    best_qty = -1
    for name in sorted(inventory):
        qty = inventory[name]
        if qty > best_qty:
            best = name
            best_qty = qty
    return "-" if best is None else best


def run_report(registry):
    """Build the four-line REPORT rollup for the current farm state."""
    season, _ = domain.season_of(registry.tick)
    weather, _, _ = domain.weather_of(registry.tick)
    planted = registry.planted()
    stocked = registry.stocked()
    progress = [plot["progress"] for plot in planted]
    ready = 0
    for plot in planted:
        if plot["progress"] >= domain.CROP_TABLE[plot["crop"]][1]:
            ready += 1
    items = [name for name in sorted(registry.inventory) if registry.inventory[name] > 0]
    qty_total = 0
    for name in registry.inventory:
        qty_total += registry.inventory[name]
    lines = ["REPORT tick=%d season=%s weather=%s cash=%d"
             % (registry.tick, season, weather, registry.cash),
             "STAT plots=%d planted=%d ready=%d mean=%d median=%d max=%d"
             % (registry.plot_count, len(planted), ready, mean_of(progress),
                median_of(progress), max(progress) if progress else 0),
             "STAT pens=%d stocked=%d starved=%d produced=%d"
             % (registry.pen_count, len(stocked), registry.starved_total(),
                registry.produced_total()),
             "STAT items=%d qty=%d value=%d top=%s"
             % (len(items), qty_total, registry.inventory_value(registry.tick),
                top_item(registry.inventory)),
             "END"]
    return lines
