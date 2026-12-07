"""Core world container, car records and snapshot/restore primitives."""

class Car:
    def __init__(self, cid, name, grip, power):
        self.cid = cid
        self.name = name
        self.grip = grip
        self.power = power
        self.damage = 0
        self.best = 0
        self.runs = 0

    def clone(self):
        other = Car(self.cid, self.name, self.grip, self.power)
        other.damage = self.damage
        other.best = self.best
        other.runs = self.runs
        return other


class World:
    def __init__(self):
        self.inited = False
        self.base = 0
        self.segments = 0
        self.runs = 0
        self.cars = {}

    def init(self, base, segments):
        self.inited = True
        self.base = base
        self.segments = segments
        self.runs = 0
        self.cars = {}

    def find(self, cid):
        return self.cars.get(cid)

    def add_car(self, cid, name, grip, power):
        car = Car(cid, name, grip, power)
        self.cars[cid] = car
        return car

    def ordered_ids(self):
        ids = list(self.cars.keys())
        ids.sort()
        return ids

    def snapshot(self):
        saved = {}
        for cid, car in self.cars.items():
            saved[cid] = car.clone()
        meta = (self.inited, self.base, self.segments, self.runs)
        return (meta, saved)

    def restore(self, snap):
        meta, saved = snap
        self.inited = meta[0]
        self.base = meta[1]
        self.segments = meta[2]
        self.runs = meta[3]
        self.cars = {}
        for cid, car in saved.items():
            self.cars[cid] = car.clone()

    def count(self):
        return len(self.cars)

    def damaged_count(self):
        total = 0
        for cid in self.ordered_ids():
            if self.cars[cid].damage > 0:
                total += 1
        return total
