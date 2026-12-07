"""Aggregate fleet statistics with integer-only means and medians."""

SECTOR_COUNT = 10


def median_value(values):
    """Median of an ascending integer list, floored for even lengths."""
    if not values:
        return 0
    size = len(values)
    middle = size // 2
    if size % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def mean_value(values):
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def busiest_sector(state):
    counts = [0] * SECTOR_COUNT
    for sid in state.ordered_ids():
        ship = state.find(sid)
        if ship is None:
            continue
        counts[ship.sector] += 1
    best = -1
    best_count = 0
    for sector in range(SECTOR_COUNT):
        if counts[sector] > best_count:
            best_count = counts[sector]
            best = sector
    return best


def collect_powers(state):
    powers = []
    for sid in state.ordered_ids():
        ship = state.find(sid)
        if ship is None:
            continue
        powers.append(ship.power)
    powers.sort()
    return powers


def cmd_stats(state, args):
    if len(args) != 0:
        return ["ERR SYNTAX"]
    powers = collect_powers(state)
    hull_total = 0
    for sid in state.ordered_ids():
        hull_total += state.find(sid).hull
    power_total = sum(powers)
    line = ("OK STATS ships=%d credits=%d fuel=%d power_total=%d hull_total=%d "
            "mean_power=%d median_power=%d top_sector=%d destroyed=%d"
            % (len(powers), state.credits, state.fuel, power_total, hull_total,
               mean_value(powers), median_value(powers), busiest_sector(state),
               state.destroyed))
    return [line]
