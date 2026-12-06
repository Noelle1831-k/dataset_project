"""Core entity containers: places, undirected route records, undo journal."""

MAX_PLACES = 1024
MAX_ROUTES = 8192
HISTORY_CAP = 256


class Place:
    __slots__ = ("pid", "name", "category", "landmark", "contact")

    def __init__(self, pid, name, category):
        self.pid = pid
        self.name = name
        self.category = category
        self.landmark = 0
        self.contact = 0

    def clone(self):
        copy = Place(self.pid, self.name, self.category)
        copy.landmark = self.landmark
        copy.contact = self.contact
        return copy


class Route:
    __slots__ = ("rid", "src", "dst", "minutes", "mode")

    def __init__(self, rid, src, dst, minutes, mode):
        self.rid = rid
        self.src = src
        self.dst = dst
        self.minutes = minutes
        self.mode = mode

    def clone(self):
        return Route(self.rid, self.src, self.dst, self.minutes, self.mode)


class Store:
    def __init__(self):
        self.places = {}
        self.routes = {}
        self.next_rid = 1
        self.history = []

    def place_count(self):
        return len(self.places)

    def route_count(self):
        return len(self.routes)

    def has_place(self, pid):
        return pid in self.places

    def get_place(self, pid):
        return self.places.get(pid)

    def add_place(self, place):
        self.places[place.pid] = place

    def remove_place(self, pid):
        if pid in self.places:
            del self.places[pid]

    def add_route(self, src, dst, minutes, mode):
        route = Route(self.next_rid, src, dst, minutes, mode)
        self.routes[route.rid] = route
        self.next_rid += 1
        return route

    def incident_routes(self, pid):
        found = []
        for rid in sorted(self.routes.keys()):
            route = self.routes[rid]
            if route.src == pid or route.dst == pid:
                found.append(route)
        return found

    def degree(self, pid):
        total = 0
        for route in self.routes.values():
            if route.src == pid or route.dst == pid:
                total += 1
        return total

    def landmark_count(self):
        total = 0
        for place in self.places.values():
            if place.landmark == 1:
                total += 1
        return total

    def contact_count(self):
        total = 0
        for place in self.places.values():
            if place.contact > 0:
                total += 1
        return total

    def extra_place(self):
        return len(self.places) >= MAX_PLACES

    def extra_route(self):
        return len(self.routes) >= MAX_ROUTES
