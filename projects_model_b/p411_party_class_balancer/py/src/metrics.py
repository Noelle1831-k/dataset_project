"""Integer statistics, aggregate rollups, and canonical output renderers."""

from domain import score_of


def basis_points(total, count):
    """Return a non-negative floor average in hundredths of a percent."""
    if count == 0:
        return 0
    return total * 100 // count


def render_filter(entries):
    """Render a FILTER result block."""
    lines = ["FILTER %d" % len(entries)]
    for entry in entries:
        lines.append("R %s %s %d %d %d" % (entry.id, entry.role,
                                           entry.power, entry.synergy, entry.cost))
    return lines


def render_leaderboard(entries):
    """Render a ranked leaderboard block."""
    lines = ["LEADERBOARD %d" % len(entries)]
    rank = 1
    for entry in entries:
        lines.append("L %d %s %d" % (rank, entry.id, score_of(entry)))
        rank += 1
    return lines


def render_recommendation(result):
    """Render the party header and one member line per selected role."""
    if result is None:
        return ["ERR NO_PARTY"]
    value, cost, members = result
    lines = ["RECOMMEND %d %d %d" % (len(members), value, cost)]
    for entry in members:
        lines.append("P %s %s" % (entry.role, entry.id))
    return lines


def render_report(registry):
    """Render counts, basis-point averages, and the best current class."""
    items = registry.all_items()
    counts = registry.role_counts()
    total_power = sum(entry.power for entry in items)
    total_synergy = sum(entry.synergy for entry in items)
    best = None
    for entry in items:
        if best is None or (-score_of(entry), entry.id) < (-score_of(best), best.id):
            best = entry
    best_id = "NONE" if best is None else best.id
    best_score = 0 if best is None else score_of(best)
    return ("REPORT total=%d tank=%d heal=%d dps=%d support=%d "
            "avg_power_bp=%d avg_synergy_bp=%d best=%s best_score=%d"
            % (len(items), counts["TANK"], counts["HEAL"], counts["DPS"],
               counts["SUPPORT"], basis_points(total_power, len(items)),
               basis_points(total_synergy, len(items)), best_id, best_score))
