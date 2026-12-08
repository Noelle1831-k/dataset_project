"""Indexed in-memory route repository and aggregate counters."""


class Registry:
    """Primary route index keyed by stable route id."""

    def __init__(self):
        self._items = {}

    def contains(self, route_id):
        return route_id in self._items

    def get(self, route_id):
        return self._items.get(route_id)

    def put(self, route):
        self._items[route.route_id] = route

    def remove(self, route_id):
        return self._items.pop(route_id, None)

    def values(self):
        return list(self._items.values())

    def count(self):
        return len(self._items)

    def total_cost(self):
        total = 0
        for route in self._items.values():
            total += route.cost
        return total

    def total_duration(self):
        total = 0
        for route in self._items.values():
            total += route.duration
        return total

    def max_distance(self):
        largest = 0
        for route in self._items.values():
            if route.distance > largest:
                largest = route.distance
        return largest
