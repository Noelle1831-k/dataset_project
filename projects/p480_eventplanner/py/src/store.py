"""Bounded entity containers and lookup helpers for events and vendors."""

MAX_VENDORS = 256
MAX_EVENTS = 128


class Vendor:
    __slots__ = ("vid", "category", "name", "price", "capacity", "rating", "tags")

    def __init__(self, vid, category, name, price, capacity, rating, tags):
        self.vid = vid
        self.category = category
        self.name = name
        self.price = price
        self.capacity = capacity
        self.rating = rating
        self.tags = tags

    def copy(self):
        return Vendor(self.vid, self.category, self.name, self.price,
                      self.capacity, self.rating, self.tags)


class Event:
    __slots__ = ("eid", "etype", "guests", "budget", "date", "reqs")

    def __init__(self, eid, etype, guests, budget, date, reqs):
        self.eid = eid
        self.etype = etype
        self.guests = guests
        self.budget = budget
        self.date = date
        self.reqs = list(reqs)

    def copy(self):
        return Event(self.eid, self.etype, self.guests, self.budget,
                     self.date, self.reqs)


class Store:
    """Holds both registries keyed by identifier."""

    def __init__(self):
        self.vendors = {}
        self.events = {}

    def add_vendor(self, vendor):
        if len(self.vendors) >= MAX_VENDORS or vendor.vid in self.vendors:
            return False
        self.vendors[vendor.vid] = vendor
        return True

    def add_event(self, event):
        if len(self.events) >= MAX_EVENTS or event.eid in self.events:
            return False
        self.events[event.eid] = event
        return True

    def vendor(self, vid):
        return self.vendors.get(vid)

    def event(self, eid):
        return self.events.get(eid)

    def vendor_order(self):
        return [self.vendors[key] for key in sorted(self.vendors)]


def new_store():
    return Store()


def snapshot(store):
    """Detached copy used by the undo stack."""
    vendors = {}
    for key, vendor in store.vendors.items():
        vendors[key] = vendor.copy()
    events = {}
    for key, event in store.events.items():
        events[key] = event.copy()
    return (vendors, events)


def restore(store, snap):
    vendors, events = snap
    store.vendors = vendors
    store.events = events
