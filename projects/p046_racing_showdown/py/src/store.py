"""Garage containers: cars by id plus the chronological race ledger."""

from parser import valid_id, valid_class, in_range, parse_int


class Car:
    def __init__(self, cid, klass, power, grip, weight):
        self.cid = cid
        self.klass = klass
        self.power = power
        self.grip = grip
        self.weight = weight
        self.level = 0
        self.slots = 0

    def effective(self):
        """Blend base attributes with upgrade level into integer race stats."""
        power = self.power + 2 * self.level
        if self.klass == "formula":
            power += 3 * self.level
        grip = self.grip + self.level
        mass = self.weight - 2 * self.level
        if mass < 1:
            mass = 1
        return (power, grip, mass)


class Garage:
    def __init__(self):
        self.cars = {}
        self.races = []

    def clear(self):
        self.cars = {}
        self.races = []

    def get(self, cid):
        return self.cars.get(cid)

    def insert(self, car):
        self.cars[car.cid] = car

    def remove(self, cid):
        if cid in self.cars:
            del self.cars[cid]
            return True
        return False

    def add_race(self, record):
        self.races.append(record)

    def pop_race(self):
        if not self.races:
            return None
        return self.races.pop()

    def drop_races(self, cid):
        kept = []
        dropped = 0
        for record in self.races:
            if record["id"] == cid:
                dropped += 1
            else:
                kept.append(record)
        self.races = kept
        return dropped

    def sorted_cars(self):
        return [self.cars[key] for key in sorted(self.cars.keys())]

    def totals(self):
        upgrades = 0
        feats = 0
        for car in self.cars.values():
            upgrades += car.level
            feats += car.slots
        return (len(self.cars), len(self.races), upgrades, feats)


def build_car(args):
    """Validate a CAR argument tuple; return (Car, None) or (None, error_code)."""
    if len(args) != 5:
        return (None, "BAD_ARG")
    cid = args[0]
    klass = args[1]
    if not valid_id(cid):
        return (None, "BAD_ID")
    if not valid_class(klass):
        return (None, "BAD_CLASS")
    power = parse_int(args[2])
    grip = parse_int(args[3])
    weight = parse_int(args[4])
    if not in_range(power, 1, 999):
        return (None, "BAD_ATTR")
    if not in_range(grip, 1, 999):
        return (None, "BAD_ATTR")
    if not in_range(weight, 1, 999):
        return (None, "BAD_ATTR")
    return (Car(cid, klass, power, grip, weight), None)
