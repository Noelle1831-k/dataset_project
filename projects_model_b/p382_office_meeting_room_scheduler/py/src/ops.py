"""Stateful scheduling operations, policy checks, and mutation journaling."""

from domain import (DomainError, ensure_host, ensure_room_fields,
                    ensure_window, make_booking, make_room)
from lexer import decode_id, decode_int, require_keys
from registry import Registry
from journal import JournalLog

ERR_CONFLICT = "CONFLICT"


class OperationEngine:
    """Applies validated mutations and records reversible snapshots."""

    def __init__(self, registry=None, journal=None):
        self.registry = registry or Registry()
        self.journal = journal or JournalLog()

    def add_room(self, parsed):
        """Create a room after checking names, bounds, and inventory limits."""
        require_keys(parsed, {"room", "capacity", "floor"})
        args = parsed.args
        room_id = decode_id(args["room"], 12)
        capacity = decode_int(args["capacity"])
        floor = decode_int(args["floor"])
        ensure_room_fields(capacity, floor)
        room = make_room(room_id, capacity, floor)
        pending = self.registry.snapshot()
        self.registry.add_room(room)
        self.journal.record(pending)
        return [f"OK ROOM {room_id} capacity={capacity} floor={floor}"]

    def book(self, parsed):
        """Reserve a conflict-free half-open interval in one room."""
        require_keys(parsed, {"room", "start", "duration", "host"})
        args = parsed.args
        room_id = decode_id(args["room"], 12)
        start = decode_int(args["start"])
        duration = decode_int(args["duration"])
        host = ensure_host(decode_id(args["host"], 16))
        ensure_window(start, duration)
        self.registry.get_room(room_id)
        if not self.registry.is_available(room_id, start, duration):
            raise DomainError(ERR_CONFLICT)
        booking_id = self.registry.next_booking_id()
        booking = make_booking(booking_id, room_id, start, duration, host)
        pending = self.registry.snapshot()
        self.registry.add_booking(booking)
        self.journal.record(pending)
        return [f"OK BOOK {booking_id} room={room_id} start={start} end={booking.end} host={host}"]

    def cancel(self, parsed):
        """Remove one booking and keep the removal in rollback history."""
        require_keys(parsed, {"booking"})
        args = parsed.args
        booking_id = decode_id(args["booking"], 12)
        booking = self.registry.get_booking(booking_id)
        pending = self.registry.snapshot()
        self.registry.remove_booking(booking_id)
        self.journal.record(pending)
        return [f"OK CANCEL {booking_id} room={booking.room_id}"]

    def rollback(self, parsed):
        """Undo a validated number of successful mutations."""
        require_keys(parsed, {"steps"})
        steps = decode_int(parsed.args["steps"])
        applied = self.journal.rollback(steps, self.registry)
        return [f"OK ROLLBACK steps={steps} applied={applied}"]
