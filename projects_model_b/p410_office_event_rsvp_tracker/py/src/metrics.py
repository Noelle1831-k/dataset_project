"""Integer-only report metrics and canonical response formatting."""

import domain


def event_report(event):
    """Calculate counts and rates for one event."""
    counts = domain.reservation_counts(event)
    return {
        "event": event["id"],
        "capacity": event["capacity"],
        "total": counts["total"],
        "yes": counts["yes"],
        "no": counts["no"],
        "wait": counts["wait"],
        "fill_bp": domain.rate_bp(counts["yes"], event["capacity"]),
        "attendance_bp": domain.rate_bp(counts["yes"], counts["total"]),
    }


def format_report(report):
    """Render the stable key order used by all language implementations."""
    return (
        "event={event} capacity={capacity} total={total} yes={yes} "
        "no={no} wait={wait} fill_bp={fill_bp} attendance_bp={attendance_bp}"
    ).format(**report)


def format_rank(position, row):
    """Render one leaderboard row without floating-point arithmetic."""
    return "rank={} event={} yes={} fill_bp={}".format(
        position, row["id"], row["yes"], row["fill_bp"]
    )
