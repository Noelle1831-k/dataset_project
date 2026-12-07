"""Predicate scans, room-usage checks, and ranked booking queries."""

from domain import Status


def filter_status(records, status):
    """Select records matching one lifecycle status."""
    return [item for item in records if item.status == status]


def used_rooms(state, kind):
    """Scan active stays for rooms consumed by a room type."""
    count = 0
    for item in filter_status(state.records, Status.ACTIVE):
        if item.kind == kind:
            count += 1
    return count


def active_rates(records):
    """Collect nightly rates from active bookings for statistical rollups."""
    return [item.rate for item in filter_status(records, Status.ACTIVE)]


def ranked_active(records):
    """Sort active stays by rate descending, then booking id ascending."""
    return sorted(filter_status(records, Status.ACTIVE),
                  key=lambda item: (-item.rate, item.booking_id))


def top_booking(records):
    """Return the highest-value active booking id, or the literal `none`."""
    ranked = ranked_active(records)
    if not ranked:
        return "none"
    return ranked[0].booking_id
