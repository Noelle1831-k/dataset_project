"""Integer statistical rollups and canonical output rendering."""
from domain import SCALE


def stats_line(records):
    """Build a compact aggregate line using exact floor averages."""
    count = len(records)
    total_uses = 0
    factor_sum = 0
    uses = []
    for record in records:
        total_uses += record.uses
        factor_sum += record.factor
        uses.append(record.uses)
    mean_factor = factor_sum // count if count else 0
    uses.sort()
    median_uses = uses[(count - 1) // 2] if count else 0
    max_uses = uses[-1] if count else 0
    return ("STATS count=%d total_uses=%d mean_factor=%d median_uses=%d max_uses=%d" %
            (count, total_uses, mean_factor, median_uses, max_uses))


def record_line(record):
    """Render one rule without floating-point formatting."""
    return ("ITEM id=%s category=%s from=%s to=%s factor=%d offset=%d uses=%d" %
            (record.ident, record.category, record.source, record.target,
             record.factor, record.offset, record.uses))


def rank_lines(records):
    """Render a leaderboard with one-based deterministic ranks."""
    lines = ["TOP count=%d" % len(records)]
    rank = 1
    for record in records:
        lines.append("RANK rank=%d id=%s category=%s uses=%d" %
                     (rank, record.ident, record.category, record.uses))
        rank += 1
    return lines


def scale_note():
    """Describe the fixed arithmetic scale for diagnostics."""
    return "SCALE=%d" % SCALE
