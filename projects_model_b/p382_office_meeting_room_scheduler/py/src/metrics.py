"""Integer statistical rollups and canonical output formatters."""

from domain import WEEK_MINUTES, DomainError

ERR_NOT_FOUND = "NOT_FOUND"


def utilization_bp(minutes, window_minutes):
    """Non-negative floor basis points for exact integer arithmetic."""
    if window_minutes <= 0:
        return 0
    return (minutes * 10000) // window_minutes


def rank_utilization(minutes, window_minutes):
    """Ranking uses the same helper to keep parity explicit."""
    return utilization_bp(minutes, window_minutes)


def room_metrics(registry, room_id):
    """Collect the room report as primitive values plus basis points."""
    room = registry.get_room(room_id)
    count = registry.booking_count(room_id)
    minutes = registry.booked_minutes(room_id, 0, WEEK_MINUTES)
    return {
        "room": room,
        "count": count,
        "minutes": minutes,
        "util_bp": utilization_bp(minutes, WEEK_MINUTES),
    }


def average_minutes(registry):
    """Mean active booking duration, rounded down; useful aggregate."""
    durations = [booking.duration for booking in registry.bookings.values()]
    if not durations:
        return 0
    return sum(durations) // len(durations)


def render_room(metrics):
    """One-line INSPECT response with stable integer fields."""
    room = metrics["room"]
    return (f"OK ROOM {room.room_id} capacity={room.capacity} floor={room.floor} "
            f"bookings={metrics['count']} minutes={metrics['minutes']} "
            f"util_bp={metrics['util_bp']}")


def render_find_row(room):
    """Availability row ordered by the search module."""
    return f"ROOM {room.room_id} floor={room.floor} capacity={room.capacity}"


def render_rank(position, room_id, minutes, util_bp):
    """Leaderboard row with stable rank and integer utilization."""
    return f"RANK {position} {room_id} minutes={minutes} util_bp={util_bp}"


def render_error(code):
    """Canonical recoverable protocol error."""
    return f"ERR {code}"
