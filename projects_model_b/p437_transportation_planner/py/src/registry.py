"""Indexed route repository with mode counters and snapshot support."""

from domain import MODES, rebuild_route


class Registry:
    """Insertion-agnostic repository keyed by route id."""

    def __init__(self):
        self.routes = {}
        self.mode_counts = {mode: 0 for mode in MODES}

    def count(self):
        """Number of live routes."""
        return len(self.routes)

    def get(self, rid):
        """Look up a route or None."""
        return self.routes.get(rid)

    def add(self, route):
        """Insert a route and bump its mode counter."""
        self.routes[route.rid] = route
        self.mode_counts[route.mode] += 1

    def update(self, rid, field, value):
        """Assign a metric on an existing route."""
        self.routes[rid].assign(field, value)

    def remove(self, rid):
        """Drop a route and decrement its mode counter."""
        route = self.routes.pop(rid)
        self.mode_counts[route.mode] -= 1
        return route

    def ordered(self):
        """All routes sorted by id, giving every view a stable base order."""
        return [self.routes[rid] for rid in sorted(self.routes)]

    def totals(self):
        """Return (dist, dur, cost) integer sums in one pass."""
        dist = 0
        dur = 0
        cost = 0
        for route in self.routes.values():
            dist += route.dist_m
            dur += route.dur_min
            cost += route.cost_cents
        return dist, dur, cost

    def export(self):
        """Freeze the registry into an id -> snapshot mapping."""
        state = {}
        for rid, route in self.routes.items():
            state[rid] = route.snapshot()
        return state

    def load(self, state):
        """Restore a frozen mapping and rebuild every mode counter."""
        self.routes = {}
        for mode in MODES:
            self.mode_counts[mode] = 0
        for rid, snap in state.items():
            route = rebuild_route(rid, snap)
            self.routes[rid] = route
            self.mode_counts[route.mode] += 1

    def mode_total(self, mode):
        """Counter lookup helper used by reports."""
        return self.mode_counts.get(mode, 0)
