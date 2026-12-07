"""Route containers and capacity-limited store operations."""

MAX_ROUTES = 200


class Route:
    __slots__ = ("rid", "origin", "dest", "distance", "minutes", "cost", "traffic")

    def __init__(self, rid, origin, dest, distance, minutes, cost, traffic):
        self.rid = rid
        self.origin = origin
        self.dest = dest
        self.distance = distance
        self.minutes = minutes
        self.cost = cost
        self.traffic = traffic

    def copy(self):
        return Route(self.rid, self.origin, self.dest, self.distance,
                     self.minutes, self.cost, self.traffic)

    def field_value(self, field):
        if field == "distance":
            return self.distance
        if field == "minutes":
            return self.minutes
        if field == "cost":
            return self.cost
        return self.traffic

    def set_field(self, field, value):
        if field == "distance":
            self.distance = value
        elif field == "minutes":
            self.minutes = value
        elif field == "cost":
            self.cost = value
        else:
            self.traffic = value


class Store:
    def __init__(self):
        self.routes = {}

    def size(self):
        return len(self.routes)

    def get(self, rid):
        return self.routes.get(rid)

    def has_capacity(self):
        return len(self.routes) < MAX_ROUTES

    def insert(self, route):
        self.routes[route.rid] = route

    def remove(self, rid):
        self.routes.pop(rid, None)

    def sorted_routes(self):
        return [self.routes[key] for key in sorted(self.routes)]

    def city_count(self):
        names = set()
        for route in self.routes.values():
            names.add(route.origin)
            names.add(route.dest)
        return len(names)
