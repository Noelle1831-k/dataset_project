"""Stateful hotel commands, policy enforcement, and journal integration."""

from domain import (HotelState, Status, ROOM_TYPES, ROOM_CAPACITY, inventory,
                    build_booking, clamp_rating)
from journal import JournalLog
from lexer import LexError, decode_id, decode_int, require_fields
from registry import BookingRegistry
from search import used_rooms


class OperationEngine:
    """Apply one validated command to the live hotel state."""

    def __init__(self):
        self.state = HotelState()
        self.journal = JournalLog()

    def initialize(self, fields):
        """Reset the hotel and clear all prior timeline history."""
        try:
            cash, rooms, staff = [
                decode_int(raw, low, high, name)
                for raw, low, high, name in zip(
                    require_fields(fields, ("cash", "rooms", "staff")),
                    (0, 1, 1), (1000000000, 500, 200),
                    ("cash", "rooms", "staff"))
            ]
        except LexError:
            return "ERR BAD_ARG"
        self.state = HotelState(True, cash, rooms, staff)
        self.journal.clear()
        return f"OK hotel=open cash={cash} rooms={rooms} staff={staff}"

    def book(self, fields):
        """Create an active booking after id, type, and room checks."""
        if not self.state.initialized:
            return "ERR EMPTY"
        try:
            booking_id, kind, nights, guests, rate = require_fields(
                fields, ("id", "type", "nights", "guests", "rate"))
            booking_id = decode_id(booking_id)
            nights = decode_int(nights, 1, 30, "nights")
            guests = decode_int(guests, 1, 4, "guests")
            rate = decode_int(rate, 1, 1000000, "rate")
        except LexError:
            return "ERR BAD_ARG"
        if kind not in ROOM_TYPES:
            return "ERR BAD_ARG"
        registry = BookingRegistry(self.state.records)
        if registry.contains(booking_id):
            return "ERR DUPLICATE"
        if guests > ROOM_CAPACITY[kind]:
            return "ERR BAD_ARG"
        if used_rooms(self.state, kind) >= inventory(self.state.rooms)[kind]:
            return "ERR FULL"
        try:
            record = build_booking(booking_id, kind, nights, guests, rate)
        except ValueError:
            return "ERR BAD_ARG"
        self.journal.capture(self.state)
        registry.append(record)
        return (f"OK booking={booking_id} type={kind} nights={nights} "
                f"guests={guests} rate={rate}")

    def modify(self, fields):
        """Change an active stay without losing nights already consumed."""
        if not self.state.initialized:
            return "ERR EMPTY"
        try:
            booking_id, nights, guests, rate = require_fields(
                fields, ("id", "nights", "guests", "rate"))
            booking_id = decode_id(booking_id)
            nights = decode_int(nights, 1, 30, "nights")
            guests = decode_int(guests, 1, 4, "guests")
            rate = decode_int(rate, 1, 1000000, "rate")
        except LexError:
            return "ERR BAD_ARG"
        record = BookingRegistry(self.state.records).find(booking_id)
        if record is None:
            return "ERR NOT_FOUND"
        if record.status != Status.ACTIVE:
            return "ERR BAD_ARG"
        consumed = record.nights - record.remaining
        new_remaining = nights - consumed
        if new_remaining <= 0 or guests > ROOM_CAPACITY[record.kind]:
            return "ERR BAD_ARG"
        self.journal.capture(self.state)
        record.nights = nights
        record.remaining = new_remaining
        record.guests = guests
        record.rate = rate
        return (f"OK booking={booking_id} nights={nights} "
                f"guests={guests} rate={rate}")

    def cancel(self, fields):
        """Cancel one active stay, charge a fee, and penalize reputation."""
        if not self.state.initialized:
            return "ERR EMPTY"
        try:
            booking_id = decode_id(require_fields(fields, ("id",))[0])
        except LexError:
            return "ERR BAD_ARG"
        record = BookingRegistry(self.state.records).find(booking_id)
        if record is None:
            return "ERR NOT_FOUND"
        if record.status != Status.ACTIVE:
            return "ERR BAD_ARG"
        fee = record.rate * record.remaining // 4
        self.journal.capture(self.state)
        record.status = Status.CANCELLED
        self.state.cancelled += 1
        self.state.cash += fee
        self.state.revenue += fee
        self.state.rating = clamp_rating(self.state.rating - 200)
        return f"OK booking={booking_id} fee={fee}"

    def step(self, fields):
        """Advance days, accrue nightly income, and update service reputation."""
        if not self.state.initialized:
            return "ERR EMPTY"
        try:
            days = decode_int(require_fields(fields, ("days",))[0], 1, 30, "days")
        except LexError:
            return "ERR BAD_ARG"
        self.journal.capture(self.state)
        earned = 0
        finished = 0
        service_limit = self.state.staff * 8
        for _ in range(days):
            for record in self.state.records:
                if record.status != Status.ACTIVE:
                    continue
                earned += record.rate
                self.state.cash += record.rate
                self.state.revenue += record.rate
                record.remaining -= 1
                if record.remaining == 0:
                    record.status = Status.COMPLETED
                    self.state.completed += 1
                    finished += 1
            load = sum(item.guests for item in BookingRegistry(
                self.state.records).active())
            if load > 0 and load <= service_limit:
                self.state.rating = clamp_rating(self.state.rating + 20)
            elif load > service_limit:
                penalty = min(500, (load - service_limit) * 100 // service_limit)
                self.state.rating = clamp_rating(self.state.rating - penalty)
            self.state.day += 1
        return (f"OK day={self.state.day} revenue={earned} "
                f"completed={finished} rating={self.state.rating}")

    def rollback(self, fields):
        """Restore the snapshot preceding the requested number of commands."""
        if not self.state.initialized:
            return "ERR EMPTY"
        try:
            steps = decode_int(require_fields(fields, ("steps",))[0], 1, 64, "steps")
        except LexError:
            return "ERR BAD_ARG"
        restored = self.journal.rollback(steps)
        if restored is None:
            return "ERR EMPTY"
        self.state = restored
        return (f"OK day={self.state.day} "
                f"active={len(BookingRegistry(self.state.records).active())} "
                f"journal={self.journal.size()}")
