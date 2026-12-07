"""Indexed booking repository and room-usage counters."""

from domain import Status


class BookingRegistry:
    """A view over a state's stable list of booking records."""

    def __init__(self, records):
        self.records = records

    def find(self, booking_id):
        """Linear id lookup returning the booking or None."""
        for record in self.records:
            if record.booking_id == booking_id:
                return record
        return None

    def contains(self, booking_id):
        """Report whether an id has ever been issued in this timeline."""
        return self.find(booking_id) is not None

    def append(self, booking):
        """Insert a validated booking into the repository."""
        self.records.append(booking)
        return booking

    def active(self):
        """Return only bookings currently occupying a room."""
        return [item for item in self.records if item.status == Status.ACTIVE]

    def used_rooms(self, kind):
        """Count active rooms of one type for inventory enforcement."""
        total = 0
        for item in self.active():
            if item.kind == kind:
                total += 1
        return total

    def status_count(self, status):
        """Aggregate records by lifecycle state."""
        return sum(1 for item in self.records if item.status == status)
