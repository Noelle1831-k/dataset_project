"""Domain entities, bounds, and invariants for room scheduling."""

from dataclasses import dataclass

ERR_ARG = "ARG"
ERR_RANGE = "RANGE"
WEEK_MINUTES = 10080
MIN_DURATION = 15
MAX_DURATION = 480
MIN_CAPACITY = 1
MAX_CAPACITY = 50
MIN_FLOOR = 0
MAX_FLOOR = 50
MAX_ROOMS = 64
MAX_BOOKINGS = 512
MAX_HISTORY = 64


class DomainError(Exception):
    """A validated domain rule failed with an ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Room:
    """A schedulable room; bookings are indexed separately."""

    room_id: str
    capacity: int
    floor: int


@dataclass
class Booking:
    """An active half-open reservation."""

    booking_id: str
    room_id: str
    start: int
    duration: int
    host: str

    @property
    def end(self):
        """Exclusive interval endpoint."""
        return self.start + self.duration


def ensure_room_fields(capacity, floor):
    """Validate room attributes and return them unchanged."""
    if capacity < MIN_CAPACITY or capacity > MAX_CAPACITY:
        raise DomainError(ERR_RANGE)
    if floor < MIN_FLOOR or floor > MAX_FLOOR:
        raise DomainError(ERR_RANGE)
    return capacity, floor


def ensure_window(start, duration, seats=None):
    """Validate a requested booking/query window and optional seat count."""
    if start < 0 or duration < MIN_DURATION or duration > MAX_DURATION:
        raise DomainError(ERR_RANGE)
    if start + duration > WEEK_MINUTES:
        raise DomainError(ERR_RANGE)
    if seats is not None and (seats < MIN_CAPACITY or seats > MAX_CAPACITY):
        raise DomainError(ERR_RANGE)
    return start, duration


def ensure_host(host):
    """Host identifiers are short and punctuation-free."""
    if not host or len(host) > 16:
        raise DomainError(ERR_ARG)
    if not all(ch.isalnum() or ch in "_-" for ch in host):
        raise DomainError(ERR_ARG)
    return host


def make_room(room_id, capacity, floor):
    """Build an invariant-checked room entity."""
    ensure_room_fields(capacity, floor)
    return Room(room_id, capacity, floor)


def make_booking(booking_id, room_id, start, duration, host):
    """Build an invariant-checked reservation entity."""
    ensure_window(start, duration)
    ensure_host(host)
    return Booking(booking_id, room_id, start, duration, host)


def overlaps(left_start, left_duration, right_start, right_duration):
    """Half-open interval intersection test used for conflict checks."""
    return left_start < right_start + right_duration and right_start < left_start + left_duration
