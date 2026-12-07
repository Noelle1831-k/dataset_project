"""Hotel domain entities, room policy constants, and invariant helpers."""

from dataclasses import dataclass, field
from enum import IntEnum


class Status(IntEnum):
    """Lifecycle of a booking record."""
    ACTIVE = 1
    COMPLETED = 2
    CANCELLED = 3


ROOM_TYPES = ("standard", "deluxe", "suite")
ROOM_CAPACITY = {"standard": 2, "deluxe": 3, "suite": 4}
BASE_RATE = {"standard": 4000, "deluxe": 7000, "suite": 11000}
INITIAL_RATING = 7000
JOURNAL_LIMIT = 64


@dataclass
class Booking:
    """A stay reserving one room of a declared type."""
    booking_id: str
    kind: str
    nights: int
    remaining: int
    guests: int
    rate: int
    status: Status = Status.ACTIVE

    def clone(self):
        """Copy the record for a journal snapshot."""
        return Booking(self.booking_id, self.kind, self.nights,
                       self.remaining, self.guests, self.rate, self.status)


@dataclass
class HotelState:
    """Complete mutable game state captured by rollback."""
    initialized: bool = False
    cash: int = 0
    rooms: int = 0
    staff: int = 0
    day: int = 0
    rating: int = INITIAL_RATING
    revenue: int = 0
    completed: int = 0
    cancelled: int = 0
    records: list = field(default_factory=list)

    def clone(self):
        """Deep-copy state; journal snapshots never alias live records."""
        return HotelState(self.initialized, self.cash, self.rooms, self.staff,
                          self.day, self.rating, self.revenue, self.completed,
                          self.cancelled, [item.clone() for item in self.records])


def inventory(rooms):
    """Split total rooms into the three deterministic room-type buckets."""
    standard = rooms // 2
    deluxe = rooms // 3
    return {"standard": standard, "deluxe": deluxe,
            "suite": rooms - standard - deluxe}


def clamp_rating(value):
    """Keep the reputation index inside its basis-point range."""
    return max(0, min(10000, value))


def build_booking(booking_id, kind, nights, guests, rate):
    """Construct a validated booking or raise ValueError for domain violations."""
    if kind not in ROOM_TYPES:
        raise ValueError("unknown room type")
    if guests < 1 or guests > ROOM_CAPACITY[kind]:
        raise ValueError("guest count exceeds room capacity")
    if nights < 1 or nights > 30:
        raise ValueError("stay length outside range")
    if rate < 1 or rate > 1000000:
        raise ValueError("rate outside range")
    return Booking(booking_id, kind, nights, nights, guests, rate)
