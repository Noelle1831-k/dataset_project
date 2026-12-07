"""Indexed route repository with aggregate mutation counters."""


class Registry:
    """Owns the current route map and stable identifier lookup."""

    def __init__(self):
        self.routes = {}
        self.adds = 0
        self.updates = 0
        self.removes = 0

    def add(self, route):
        """Insert a route unless its identifier is already registered."""
        if route.rid in self.routes:
            return "ERR DUPLICATE"
        self.routes[route.rid] = route
        self.adds += 1
        return None

    def get(self, rid):
        """Look up a route by identifier, returning None when absent."""
        return self.routes.get(rid)

    def remove(self, rid):
        """Remove a route and report whether it existed."""
        if rid not in self.routes:
            return "ERR NOT_FOUND"
        del self.routes[rid]
        self.removes += 1
        return None

    def replace_all(self, routes):
        """Atomically replace the index after a journal replay."""
        self.routes = {}
        for rid, route in routes.items():
            self.routes[rid] = route.clone()
        self.adds = len(self.routes)
        self.updates = 0
        self.removes = 0

    def all_routes(self):
        """Return routes in stable identifier order."""
        return [self.routes[rid] for rid in sorted(self.routes)]

    def count(self):
        return len(self.routes)

    def places(self):
        """Return the sorted set of endpoints referenced by live routes."""
        found = set()
        for route in self.routes.values():
            found.add(route.src)
            found.add(route.dst)
        return sorted(found)
