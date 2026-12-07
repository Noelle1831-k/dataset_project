"""Predicate filtering, window clipping, and deterministic ranking."""

from domain import (DomainError, MAX_FLOOR, MAX_CAPACITY, MIN_CAPACITY,
                    WEEK_MINUTES, ensure_window)
from metrics import rank_utilization

ERR_RANGE = "RANGE"


def available_rooms(registry, start, duration, seats, floor=None):
    """Filter rooms by seats, optional floor, and interval availability."""
    ensure_window(start, duration, seats)
    if floor is not None and (floor < 0 or floor > MAX_FLOOR):
        raise DomainError(ERR_RANGE)
    candidates = []
    for room_id in registry.room_ids():
        room = registry.get_room(room_id)
        if room.capacity < seats:
            continue
        if floor is not None and room.floor != floor:
            continue
        if not registry.is_available(room_id, start, duration):
            continue
        candidates.append(room)
    candidates.sort(key=lambda room: (room.floor, room.capacity, room.room_id))
    return candidates


def leaderboard_rows(registry, limit, from_min=0, to_min=WEEK_MINUTES):
    """Rank rooms by clipped booked minutes with room-ID tie breaking."""
    if limit < 1 or limit > 50:
        raise DomainError(ERR_RANGE)
    if from_min < 0 or to_min > WEEK_MINUTES or from_min >= to_min:
        raise DomainError(ERR_RANGE)
    window = to_min - from_min
    scored = []
    for room_id in registry.room_ids():
        minutes = registry.booked_minutes(room_id, from_min, to_min)
        scored.append((room_id, minutes, rank_utilization(minutes, window)))
    scored.sort(key=lambda row: (-row[1], row[0]))
    return scored[:limit]
