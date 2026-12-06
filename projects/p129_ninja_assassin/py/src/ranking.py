"""Deterministic multi-key ranking of live marks by mission worth."""

from store import alive_targets, target_value


def rank_key(mission, target):
    """Descending worth, then left-most position, then lexicographic id."""
    return (-target_value(mission, target), target.pos, target.tid)


def ranked(mission, limit):
    """Stable insertion into a bounded list keeps memory flat for large rosters."""
    rows = alive_targets(mission)
    ordered = sorted(rows, key=lambda t: rank_key(mission, t))
    if limit < len(ordered):
        return ordered[:limit]
    return ordered


def rank_lines(mission, limit):
    rows = ranked(mission, limit)
    out = ["count=%d" % len(rows)]
    slot = 0
    while slot < len(rows):
        t = rows[slot]
        out.append("R %d %s %d" % (slot + 1, t.tid, target_value(mission, t)))
        slot += 1
    return out


def best_target(mission):
    """Highest worth live mark, used by the advisory EVAL summary."""
    rows = ranked(mission, 1)
    if len(rows) == 0:
        return None
    return rows[0]


def rank_summary(mission):
    best = best_target(mission)
    if best is None:
        return "OK BEST none remain=%d" % len(alive_targets(mission))
    return "OK BEST id=%s value=%d remain=%d" % (
        best.tid, target_value(mission, best), len(alive_targets(mission)))
