"""Indexed room and booking repository with aggregate helpers."""

import copy

from domain import (DomainError, MAX_BOOKINGS, MAX_ROOMS, MIN_DURATION,
                    MAX_DURATION, WEEK_MINUTES)

ERR_EXISTS = "EXISTS"
ERR_LIMIT = "LIMIT"
ERR_NOT_FOUND = "NOT_FOUND"


class Registry:
    """Owns entities and supplies deterministic lookups and counters."""

    def __init__(self):
        self.rooms = {}
        self.bookings = {}
        self.next_booking = 1

    def snapshot(self):
        """Capture the complete state before a mutation."""
        return copy.deepcopy((self.rooms, self.bookings, self.next_booking))

    def restore(self, snapshot):
        """Replace all mutable state from a previously captured snapshot."""
        self.rooms, self.bookings, self.next_booking = copy.deepcopy(snapshot)

    def add_room(self, room):
        """Insert a unique room within the fixed inventory limit."""
        if room.room_id in self.rooms:
            raise DomainError(ERR_EXISTS)
        if len(self.rooms) >= MAX_ROOMS:
            raise DomainError(ERR_LIMIT)
        self.rooms[room.room_id] = room

    def get_room(self, room_id):
        """Look up a room or raise the canonical not-found error."""
        room = self.rooms.get(room_id)
        if room is None:
            raise DomainError(ERR_NOT_FOUND)
        return room

    def add_booking(self, booking):
        """Insert a booking and advance the monotonic public sequence."""
        if len(self.bookings) >= MAX_BOOKINGS:
            raise DomainError(ERR_LIMIT)
        self.bookings[booking.booking_id] = booking
        self.next_booking += 1

    def get_booking(self, booking_id):
        """Look up an active booking."""
        booking = self.bookings.get(booking_id)
        if booking is None:
            raise DomainError(ERR_NOT_FOUND)
        return booking

    def remove_booking(self, booking_id):
        """Delete an active booking from the repository."""
        booking = self.get_booking(booking_id)
        del self.bookings[booking_id]
        return booking

    def next_booking_id(self):
        """Return the next externally visible booking identifier."""
        return "B" + str(self.next_booking)

    def room_ids(self):
        """Stable lexical ordering for all room-facing output."""
        return sorted(self.rooms)

    def bookings_for(self, room_id):
        """Active bookings belonging to one room."""
        return [b for b in self.bookings.values() if b.room_id == room_id]

    def is_available(self, room_id, start, duration):
        """Conflict test across all active reservations for a room."""
        for booking in self.bookings.values():
            if booking.room_id != room_id:
                continue
            left = booking.start
            left_end = booking.end
            right_end = start + duration
            if start < left_end and left < right_end:
                return False
        return True

    def booked_minutes(self, room_id, from_min=0, to_min=WEEK_MINUTES):
        """Sum reservations clipped to a closed-open analysis window."""
        total = 0
        for booking in self.bookings.values():
            if booking.room_id != room_id:
                continue
            left = max(booking.start, from_min)
            right = min(booking.end, to_min)
            if right > left:
                total += right - left
        return total

    def booking_count(self, room_id):
        """Count active bookings, independent of the report window."""
        return sum(1 for b in self.bookings.values() if b.room_id == room_id)

    def validate_duration(self, duration):
        """Central duration guard shared by booking and availability ops."""
        if duration < MIN_DURATION or duration > MAX_DURATION:
            raise DomainError("RANGE")
        return duration
