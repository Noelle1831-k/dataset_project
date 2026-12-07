"""Integer statistical rollups and canonical report formatting."""
from domain import ACTIVE, EVADED, NEUTRALIZED


def lower_median(values):
    """Return the lower middle value for an even-sized sorted sample."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def nearest_rank_p90(values):
    """Return the nearest-rank 90th percentile using integer index math."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (9 * len(ordered) + 9) // 10
    return ordered[rank - 1]


def top_by(targets, field):
    """Select the largest field, breaking ties by ascending id."""
    if not targets:
        return None
    return min(targets, key=lambda target: (-getattr(target, field), target.id))


def compute_metrics(targets, journal_depth):
    """Build the report dictionary from live entities and journal depth."""
    total = len(targets)
    threats = [target.threat for target in targets]
    bounties = [target.bounty for target in targets]
    active = sum(1 for target in targets if target.status == ACTIVE)
    neutralized = sum(1 for target in targets if target.status == NEUTRALIZED)
    evaded = sum(1 for target in targets if target.status == EVADED)
    threat_top = top_by(targets, "threat")
    bounty_top = top_by(targets, "bounty")
    return {
        "total": total,
        "active": active,
        "neutralized": neutralized,
        "evaded": evaded,
        "avg_threat": sum(threats) // total if total else 0,
        "median_threat": lower_median(threats),
        "p90_threat": nearest_rank_p90(threats),
        "avg_bounty": sum(bounties) // total if total else 0,
        "outliers": sum(1 for value in threats if value >= 800),
        "top_threat": f"{threat_top.id}:{threat_top.threat}" if threat_top else "-",
        "top_bounty": f"{bounty_top.id}:{bounty_top.bounty}" if bounty_top else "-",
        "journal": journal_depth,
    }


def format_report(stats):
    """Render the stable one-line REPORT record in a fixed key order."""
    return ("REPORT total={total} active={active} neutralized={neutralized} evaded={evaded} "
            "avg_threat={avg_threat} median_threat={median_threat} p90_threat={p90_threat} "
            "avg_bounty={avg_bounty} outliers={outliers} top_threat={top_threat} "
            "top_bounty={top_bounty} journal={journal}").format(**stats)


def run_report(targets, journal_depth):
    """Produce the complete REPORT response lines."""
    return [format_report(compute_metrics(targets, journal_depth))]
