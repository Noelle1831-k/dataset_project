"""Entity container, identifier index and undo buffer."""

from parser import ParseError

MAX_ROUTES = 200
HISTORY_MAX = 512


class Store:
    """Holds every live leg plus the reverse-operation log."""

    def __init__(self):
        self.routes = {}
        self.sequence = 0
        self.history = []

    def count(self):
        return len(self.routes)

    def full(self):
        return len(self.routes) >= MAX_ROUTES

    def has(self, rid):
        return rid in self.routes

    def get(self, rid):
        return self.routes.get(rid)

    def need(self, rid):
        leg = self.routes.get(rid)
        if leg is None:
            raise ParseError("NOENT")
        return leg

    def ids(self):
        return list(self.routes.keys())

    def sorted_ids(self):
        return sorted(self.routes.keys())

    def insert(self, leg):
        """Insert a leg, assigning a fresh sequence number only if absent."""
        if leg.get("seq") is None:
            self.sequence += 1
            leg["seq"] = self.sequence
        self.routes[leg["id"]] = leg
        return leg

    def remove(self, rid):
        leg = self.routes.pop(rid)
        return leg

    def record(self, entry):
        self.history.append(entry)
        while len(self.history) > HISTORY_MAX:
            self.history.pop(0)

    def last_entry(self):
        if not self.history:
            return None
        return self.history[-1]

    def drop_entry(self):
        if self.history:
            self.history.pop()
