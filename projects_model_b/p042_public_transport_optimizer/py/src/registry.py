"""Indexed route repository and aggregate counters."""
from lexer import CliError

class Registry:
    """Dictionary-backed route store with explicit domain errors."""
    def __init__(self):
        self._routes = {}
        self.added = 0
        self.removed = 0

    def count(self):
        """Return the number of active routes."""
        return len(self._routes)

    def add(self, route):
        """Insert a new route or reject a duplicate identifier."""
        if route.id in self._routes:
            raise CliError("ERR_EXISTS")
        self._routes[route.id] = route
        self.added += 1

    def get(self, route_id):
        """Look up a route by identifier."""
        route = self._routes.get(route_id)
        if route is None:
            raise CliError("ERR_NOT_FOUND")
        return route

    def replace(self, route):
        """Replace an existing route after validation."""
        if route.id not in self._routes:
            raise CliError("ERR_NOT_FOUND")
        self._routes[route.id] = route

    def remove(self, route_id):
        """Remove an active route."""
        if route_id not in self._routes:
            raise CliError("ERR_NOT_FOUND")
        del self._routes[route_id]
        self.removed += 1

    def all_routes(self):
        """Return active routes in stable identifier order."""
        return [self._routes[key] for key in sorted(self._routes)]

    def mode_counts(self):
        """Aggregate active route counts by transport mode."""
        counts = {mode: 0 for mode in ("BUS", "METRO", "TRAM", "RAIL")}
        for route in self._routes.values():
            counts[route.mode] = counts.get(route.mode, 0) + 1
        return counts

    def snapshot(self):
        """Create a rollback-safe copy of the index."""
        return dict(self._routes)

    def restore(self, snapshot):
        """Restore an index snapshot."""
        self._routes = dict(snapshot)
