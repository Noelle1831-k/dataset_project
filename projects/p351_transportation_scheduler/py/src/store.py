MAX_ROUTES = 1024
MAX_HISTORY = 1024


class Store:
    def __init__(self):
        self.routes = {}

    def find(self, route_id):
        return self.routes.get(route_id)

    def add(self, route):
        if len(self.routes) >= MAX_ROUTES:
            return "ERR FULL"
        if route["id"] in self.routes:
            return "ERR DUP_ID"
        self.routes[route["id"]] = dict(route)
        return "OK"

    def remove(self, route_id):
        if route_id not in self.routes:
            return None
        return self.routes.pop(route_id)

    def count(self):
        total = 0
        for _ in self.routes:
            total += 1
        return total

    def ordered(self):
        items = []
        for key in sorted(self.routes):
            items.append(self.routes[key])
        return items


def effective_time(route):
    extra = (route["duration"] * route["traffic"]) // 100
    return route["duration"] + extra


def copy_route(route):
    return {
        "id": route["id"],
        "origin": route["origin"],
        "destination": route["destination"],
        "mode": route["mode"],
        "distance": route["distance"],
        "duration": route["duration"],
        "cost": route["cost"],
        "traffic": route["traffic"],
    }
