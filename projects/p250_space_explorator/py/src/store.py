"""Entity container and shared state initialization."""

MAX_BODIES = 256
MAX_HISTORY = 2048


class Store:
    def __init__(self):
        self.bodies = {}
        self.history = []

    def find(self, body_id):
        return self.bodies.get(body_id)

    def insert(self, body):
        if body["id"] in self.bodies:
            return False
        self.bodies[body["id"]] = body
        return True

    def remove(self, body_id):
        return self.bodies.pop(body_id, None)

    def count(self):
        return len(self.bodies)

    def sorted_ids(self):
        return sorted(self.bodies.keys())


def build_body(body_id, name, body_type, dist, radius, moons):
    return {
        "id": body_id,
        "name": name,
        "type": body_type,
        "dist": dist,
        "radius": radius,
        "moons": moons,
    }


def snapshot(body):
    return dict(body)
