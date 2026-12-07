"""Race entities, status constants and invariant checks."""

LAP_DISTANCE = 1000
SNAPSHOT_LIMIT = 512

STATUS_RUNNING = "RUNNING"
STATUS_FINISHED = "FINISHED"
STATUS_TIMEOUT = "TIMEOUT"
STATUS_OUT_OF_FUEL = "OUT_OF_FUEL"
STATUS_WORN = "WORN"
TERMINAL_STATUSES = (STATUS_FINISHED, STATUS_TIMEOUT, STATUS_OUT_OF_FUEL, STATUS_WORN)

MODE_TABLE = {
    "eco": {"mult": 60, "fuel_num": 2, "wear_div": 50, "bonus": 4, "lat": 0},
    "normal": {"mult": 100, "fuel_num": 3, "wear_div": 25, "bonus": 8, "lat": 2},
    "push": {"mult": 130, "fuel_num": 5, "wear_div": 10, "bonus": 15, "lat": 5},
}
MODE_NAMES = ("eco", "normal", "push")


class Car:
    """One registered machine with its mutable race telemetry."""

    __slots__ = ("cid", "name", "speed", "grip", "cap", "dist", "ticks",
                 "fuel", "wear", "bonus", "moves", "status")

    def __init__(self, cid, name, speed, grip, fuel):
        self.cid = cid
        self.name = name
        self.speed = speed
        self.grip = grip
        self.cap = fuel
        self.dist = 0
        self.ticks = 0
        self.fuel = fuel
        self.wear = 0
        self.bonus = 0
        self.moves = 0
        self.status = STATUS_RUNNING

    def active(self):
        return self.status == STATUS_RUNNING

    def snapshot(self):
        return (self.cid, self.dist, self.ticks, self.fuel, self.wear,
                self.bonus, self.moves, self.status)

    def restore(self, snap):
        (_, self.dist, self.ticks, self.fuel, self.wear,
         self.bonus, self.moves, self.status) = snap


class Session:
    """Championship-level configuration and aggregate counters."""

    def __init__(self, track, laps, limit):
        self.track = track
        self.laps = laps
        self.limit = limit
        self.moves = 0
        self.undos = 0

    def target_distance(self):
        return self.laps * LAP_DISTANCE


def mode_of(name):
    return MODE_TABLE[name]


def valid_car(car):
    if car.speed < 10 or car.speed > 400:
        return False
    if car.grip < 0 or car.grip > 100:
        return False
    if car.fuel < 0 or car.fuel > car.cap:
        return False
    if car.wear < 0 or car.wear > 100:
        return False
    return car.dist >= 0 and car.ticks >= 0 and car.bonus >= 0
