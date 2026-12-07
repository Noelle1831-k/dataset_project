"""Indexed entity repository, lookup helpers and aggregate counters."""


class Registry:
    """In-memory repository for events, vendors and confirmed bookings."""

    def __init__(self):
        self.events = {}
        self.vendors = {}
        self.bookings = []
        self.counters = {"events": 0, "vendors": 0, "bookings": 0, "rollbacks": 0}

    def add_event(self, event):
        """Insert an event, rejecting duplicate identifiers."""
        if event.eid in self.events:
            return "ERR DUP"
        self.events[event.eid] = event
        self.counters["events"] += 1
        return None

    def add_vendor(self, vendor):
        """Insert a vendor, rejecting duplicate identifiers."""
        if vendor.vid in self.vendors:
            return "ERR DUP"
        self.vendors[vendor.vid] = vendor
        self.counters["vendors"] += 1
        return None

    def add_booking(self, booking):
        """Append a confirmed booking and bump the aggregate counter."""
        self.bookings.append(booking)
        self.counters["bookings"] += 1
        return None

    def get_event(self, eid):
        """Return the event or None when the identifier is unknown."""
        return self.events.get(eid)

    def get_vendor(self, vid):
        """Return the vendor or None when the identifier is unknown."""
        return self.vendors.get(vid)

    def bookings_for(self, eid):
        """Collect all bookings belonging to one event."""
        return [booking for booking in self.bookings if booking.eid == eid]

    def booked_vendor_ids(self, eid):
        """Set of vendor ids already committed to the event."""
        return {booking.vid for booking in self.bookings_for(eid)}

    def booked_categories(self, eid):
        """Set of categories already filled for the event."""
        return {booking.category for booking in self.bookings_for(eid)}

    def spent(self, eid):
        """Total committed fee for the event, in cents."""
        return sum(booking.fee for booking in self.bookings_for(eid))

    def snapshot(self):
        """Capture an immutable-enough deep copy for the rollback journal."""
        return (dict(self.events), dict(self.vendors), list(self.bookings),
                dict(self.counters))

    def restore(self, snapshot):
        """Reinstate a previously captured snapshot."""
        self.events = dict(snapshot[0])
        self.vendors = dict(snapshot[1])
        self.bookings = list(snapshot[2])
        self.counters = dict(snapshot[3])
