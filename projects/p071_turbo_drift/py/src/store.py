"""Session, car registry and event containers."""


class Store:
    def __init__(self):
        self.cars = {}
        self.events = []
        self.history = []
        self.reset(0, 0)
        self.ready = False

    def reset(self, track, grip):
        self.ready = True
        self.track = track
        self.grip = grip
        self.pos = 0
        self.score = 0
        self.combo = 0
        self.tire = 0
        self.seq = 0
        self.active = None
        self.cars = {}
        self.events = []
        self.history = []

    def find_car(self, cid):
        return self.cars.get(cid)

    def ordered_cars(self):
        return [self.cars[key] for key in sorted(self.cars.keys())]

    def add_car(self, cid, power, grip):
        car = self.find_car(cid)
        mode = "update"
        if car is None:
            if len(self.cars) >= 128:
                return None
            car = {"id": cid, "power": power, "grip": grip, "best": 0, "runs": 0}
            self.cars[cid] = car
            mode = "add"
        else:
            car["power"] = power
            car["grip"] = grip
        return car, mode

    def remove_car(self, cid):
        car = self.find_car(cid)
        if car is None:
            return False
        if self.active == cid:
            return None
        del self.cars[cid]
        return True

    def make_snapshot(self, car):
        return {
            "pos": self.pos,
            "score": self.score,
            "combo": self.combo,
            "tire": self.tire,
            "seq": self.seq,
            "event_count": len(self.events),
            "car_id": car["id"],
            "best": car["best"],
            "runs": car["runs"],
        }

    def push_snapshot(self, snapshot):
        if len(self.history) >= 4096:
            self.history.pop(0)
        self.history.append(snapshot)

    def restore(self, snapshot):
        self.pos = snapshot["pos"]
        self.score = snapshot["score"]
        self.combo = snapshot["combo"]
        self.tire = snapshot["tire"]
        self.seq = snapshot["seq"]
        del self.events[snapshot["event_count"]:]
        car = self.find_car(snapshot["car_id"])
        if car is not None:
            car["best"] = snapshot["best"]
            car["runs"] = snapshot["runs"]
