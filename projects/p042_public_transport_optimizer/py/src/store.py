"""Entity containers for stops and directed routes plus indexing helpers."""

from parser import MAX_ROUTES, MAX_STOPS


class Store:
    """All mutable network state; ids are unique inside each container."""

    def __init__(self):
        self.stops = {}
        self.routes = {}

    def stop_count(self):
        return len(self.stops)

    def route_count(self):
        return len(self.routes)

    def has_stop(self, stop_id):
        return stop_id in self.stops

    def has_route(self, route_id):
        return route_id in self.routes

    def get_route(self, route_id):
        return self.routes.get(route_id)

    def get_zone(self, stop_id):
        return self.stops.get(stop_id)

    def add_stop(self, stop_id, zone):
        if len(self.stops) >= MAX_STOPS:
            return False
        self.stops[stop_id] = zone
        return True

    def remove_stop(self, stop_id):
        return self.stops.pop(stop_id, None)

    def add_route(self, route):
        if route["id"] not in self.routes and len(self.routes) >= MAX_ROUTES:
            return False
        self.routes[route["id"]] = route
        return True

    def remove_route(self, route_id):
        return self.routes.pop(route_id, None)

    def stop_ids(self):
        return list(self.stops.keys())

    def route_ids(self):
        return list(self.routes.keys())

    def routes_from(self, stop_id):
        selected = []
        for route_id in self.routes:
            route = self.routes[route_id]
            if route["from"] == stop_id:
                selected.append(route)
        return selected

    def out_degree(self, stop_id):
        count = 0
        for route_id in self.routes:
            if self.routes[route_id]["from"] == stop_id:
                count += 1
        return count

    def in_degree(self, stop_id):
        count = 0
        for route_id in self.routes:
            if self.routes[route_id]["to"] == stop_id:
                count += 1
        return count

    def zone_count(self):
        seen = {}
        for stop_id in self.stops:
            zone = self.stops[stop_id]
            seen[zone] = True
        return len(seen)
