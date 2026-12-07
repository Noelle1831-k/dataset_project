"""Statistical rollups and REPORT formatting."""

from domain import alert_cutoff, utilization
from lexer import reject_extra


def mean_bps(values):
    """Integer-floor arithmetic mean of utilization values."""
    total = 0
    for value in values:
        total += value
    return total // len(values) if values else 0


def median_bps(values):
    """Exact lower-middle/floor-average median without float rounding."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def peak_asset(assets):
    """Choose the highest-utilization asset, resolving ties by smallest id."""
    choice = None
    choice_util = -1
    for asset in assets:
        util = utilization(asset)
        if util > choice_util or (util == choice_util and
                                  (choice is None or asset.ident < choice.ident)):
            choice = asset
            choice_util = util
    return choice, choice_util


def handle_report(registry, journal, fields):
    """Build the aggregate network report; stray arguments are rejected."""
    reject_extra(fields, set())
    assets = registry.sorted_assets()
    flow, capacity = registry.totals()
    utils = [utilization(asset) for asset in assets]
    peak, peak_util = peak_asset(assets)
    cutoff = alert_cutoff(registry.mode)
    alerts = sum(1 for util in utils if util > cutoff)
    if peak is None:
        peak_id = "NONE"
        peak_util = 0
    else:
        peak_id = peak.ident
    return ["REPORT tick=%d cap=%d mode=%s assets=%d flow=%d capacity=%d "
            "mean_util=%d median_util=%d peak=%s peak_util=%d alerts=%d "
            "history=%d" % (registry.tick, registry.cap, registry.mode,
                            len(assets), flow, capacity, mean_bps(utils),
                            median_bps(utils), peak_id, peak_util, alerts,
                            journal.size())]
