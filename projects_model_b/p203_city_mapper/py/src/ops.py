"""Stateful registration, mutation, removal, and path-planning operations."""
from domain import CityError, build_route, build_station, checked_int, checked_status
from domain import effective_minutes

INF = (10 ** 30, 10 ** 30, 10 ** 30, 10 ** 30, 10 ** 30, "~", "~")


class OperationEngine:
    """Apply validated protocol operations to a registry and its journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        journal.reset(registry.snapshot())

    def register(self, params):
        entity = params.get("entity")
        if entity == "station":
            station = build_station(params)
            self.registry.add_station(station)
            self.journal.record(self.registry.snapshot())
            return ["OK REGISTERED type=station id=" + station["id"]]
        if entity == "route":
            route = build_route(params)
            if self.registry.station(route["from"]) is None:
                raise CityError("NOT_FOUND")
            if self.registry.station(route["to"]) is None:
                raise CityError("NOT_FOUND")
            self.registry.add_route(route)
            self.journal.record(self.registry.snapshot())
            return ["OK REGISTERED type=route id=" + route["id"]]
        raise CityError("ARG")

    def update(self, params):
        route_id = params.get("id")
        route = self.registry.route(route_id)
        if route is None:
            raise CityError("NOT_FOUND")
        mutable = [key for key in ("minutes", "traffic", "status", "fare",
                                   "distance", "emission") if key in params]
        if not mutable:
            raise CityError("ARG")
        staged = dict(route)
        if "minutes" in params:
            staged["minutes"] = checked_int(params.get("minutes"), 1, 1440)
        if "traffic" in params:
            staged["traffic"] = checked_int(params.get("traffic"), 0, 5000)
        if "status" in params:
            staged["status"] = checked_status(params.get("status"))
        if "fare" in params:
            staged["fare"] = checked_int(params.get("fare"), 0, 100000)
        if "distance" in params:
            staged["distance"] = checked_int(params.get("distance"), 1, 100000)
        if "emission" in params:
            staged["emission"] = checked_int(params.get("emission"), 0, 100000)
        self.registry.routes[route_id] = staged
        self.journal.record(self.registry.snapshot())
        return ["OK UPDATED id=" + route_id]

    def remove(self, params):
        entity_id = params.get("id")
        if self.registry.route(entity_id) is not None:
            self.registry.remove_route(entity_id)
            self.journal.record(self.registry.snapshot())
            return ["OK REMOVED id=" + entity_id + " cascaded=0"]
        if self.registry.station(entity_id) is not None:
            cascaded = self.registry.remove_station(entity_id)
            self.journal.record(self.registry.snapshot())
            return ["OK REMOVED id=" + entity_id + " cascaded=" + str(len(cascaded))]
        raise CityError("NOT_FOUND")

    def plan(self, params):
        origin = params.get("from")
        target = params.get("to")
        preference = params.get("preference")
        if preference not in ("fast", "cheap", "green"):
            raise CityError("ARG")
        if self.registry.station(origin) is None or self.registry.station(target) is None:
            raise CityError("NOT_FOUND")
        if origin == target:
            return ["OK PLAN mode=" + preference + " cost=0 minutes=0 fare=0 hops=0 path=" + origin]
        labels = {origin: (0, 0, 0, 0, 0, "", origin)}
        settled = set()
        while len(settled) < len(labels):
            frontier = [node for node in labels if node not in settled]
            node = min(frontier, key=lambda item: labels[item])
            if node == target:
                break
            settled.add(node)
            base = labels[node]
            for route in self.registry.routes_from(node):
                effective = effective_minutes(route)
                if preference == "fast":
                    primary = base[0] + effective
                elif preference == "cheap":
                    primary = base[0] + route["fare"]
                else:
                    primary = base[0] + route["emission"]
                next_id = route["to"]
                route_path = (base[5] + "/" + route["id"]) if base[5] else route["id"]
                candidate = (
                    primary,
                    base[1] + effective,
                    base[2] + route["fare"],
                    base[3] + route["emission"],
                    base[4] + 1,
                    route_path,
                    base[6] + "|" + next_id,
                )
                if candidate < labels.get(next_id, INF):
                    labels[next_id] = candidate
        if target not in labels:
            raise CityError("NO_ROUTE")
        final = labels[target]
        route_ids = final[5].split("/") if final[5] else []
        stations = final[6].split("|")
        token_path = stations[0]
        for index, route_id in enumerate(route_ids):
            token_path += "|" + route_id + "|" + stations[index + 1]
        return ["OK PLAN mode=" + preference + " cost=" + str(final[0]) +
                " minutes=" + str(final[1]) + " fare=" + str(final[2]) +
                " hops=" + str(final[4]) + " path=" + token_path]

    def rollback(self, params):
        steps = checked_int(params.get("steps"), 1, MAX_ROLLBACK)
        state = self.journal.rollback(steps)
        self.registry.restore(state)
        return ["OK ROLLBACK steps=" + str(steps)]


MAX_ROLLBACK = 200
