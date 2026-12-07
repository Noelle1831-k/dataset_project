"""Indexed station/route repository and entity lookup helpers."""
from domain import CityError


class Registry:
    """Mutable entity store with deterministic id indexes."""

    def __init__(self):
        self.stations = {}
        self.routes = {}

    def has_any(self, entity_id):
        return entity_id in self.stations or entity_id in self.routes

    def add_station(self, station):
        if self.has_any(station["id"]):
            raise CityError("DUPLICATE")
        self.stations[station["id"]] = station

    def add_route(self, route):
        if self.has_any(route["id"]):
            raise CityError("DUPLICATE")
        self.routes[route["id"]] = route

    def station(self, station_id):
        return self.stations.get(station_id)

    def route(self, route_id):
        return self.routes.get(route_id)

    def remove_route(self, route_id):
        self.routes.pop(route_id, None)

    def remove_station(self, station_id):
        """Remove a station and return ids of incident routes that disappear."""
        self.stations.pop(station_id, None)
        incident = [rid for rid, route in self.routes.items()
                    if route["from"] == station_id or route["to"] == station_id]
        for route_id in sorted(incident):
            self.routes.pop(route_id, None)
        return sorted(incident)

    def all_stations(self):
        return [self.stations[key] for key in sorted(self.stations)]

    def all_routes(self):
        return [self.routes[key] for key in sorted(self.routes)]

    def routes_from(self, station_id):
        return [route for route in self.all_routes()
                if route["from"] == station_id and route["status"] == "open"]

    def snapshot(self):
        return (
            {key: dict(value) for key, value in self.stations.items()},
            {key: dict(value) for key, value in self.routes.items()},
        )

    def restore(self, state):
        stations, routes = state
        self.stations = {key: dict(value) for key, value in stations.items()}
        self.routes = {key: dict(value) for key, value in routes.items()}
