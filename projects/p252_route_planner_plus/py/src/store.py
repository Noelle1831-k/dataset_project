"""In-memory route catalog with snapshots for reversible mutations."""


class RouteStore:
    def __init__(self):
        self.routes = {}

    def get(self, rid):
        return self.routes.get(rid)

    def has(self, rid):
        return rid in self.routes

    def put(self, route):
        self.routes[route["id"]] = dict(route)

    def remove(self, rid):
        self.routes.pop(rid, None)

    def count(self):
        return len(self.routes)

    def ids(self):
        return sorted(self.routes.keys())

    def snapshot(self):
        saved = {}
        for rid in self.routes:
            saved[rid] = dict(self.routes[rid])
        return saved

    def restore(self, saved):
        self.routes = {}
        for rid in saved:
            self.routes[rid] = dict(saved[rid])


def clone_route(route):
    copied = {}
    for key in route:
        copied[key] = route[key]
    return copied


def ordered_routes(store):
    result = []
    for rid in store.ids():
        result.append(store.get(rid))
    return result
