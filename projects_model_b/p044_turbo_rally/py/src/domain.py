"""Rally domain entities, constants, invariant checks and run physics."""

CLASSES = ("buggy", "truck", "rally")
WEATHERS = {"dry": 0, "wet": 1, "mud": 2, "snow": 3}
WEATHER_PENALTY = (0, 3500, 7000, 11000)
CLASS_PENALTY = {"rally": 0, "buggy": 1000, "truck": 2500}
STATUSES = ("finished", "dnf")


class Vehicle:
    """A rugged rally machine and its four tunable performance attributes."""

    def __init__(self, ident, name, klass, grip, power, mass, durability):
        self.id = ident
        self.name = name
        self.klass = klass
        self.grip = grip
        self.power = power
        self.mass = mass
        self.durability = durability
        self.tunes = 0

    def cloned(self):
        """Return an independent copy for journal snapshots."""
        other = Vehicle(self.id, self.name, self.klass, self.grip,
                        self.power, self.mass, self.durability)
        other.tunes = self.tunes
        return other


class Attempt:
    """One immutable stage attempt."""

    def __init__(self, ident, stage, weather, time_ms, wear, status):
        self.id = ident
        self.stage = stage
        self.weather = weather
        self.time_ms = time_ms
        self.wear = wear
        self.status = status


def valid_class(text):
    """Normalize and validate a vehicle class."""
    value = text.lower()
    if value not in CLASSES:
        raise ValueError("BAD_CLASS")
    return value


def valid_weather(text):
    """Normalize and validate a weather condition."""
    value = text.lower()
    if value not in WEATHERS:
        raise ValueError("BAD_WEATHER")
    return value


def ascii_sum(text):
    """Stable checksum used for integer-only stage jitter."""
    total = 0
    for ch in text:
        total += ord(ch)
    return total


def simulate(vehicle, stage, weather, surface):
    """Apply the documented integer physics and return a new Attempt."""
    code = WEATHERS[weather]
    wear = surface * 8 + code * 5 + vehicle.mass // 10
    if wear > vehicle.durability:
        return Attempt(vehicle.id, stage, weather, 0, wear, "dnf")
    jitter = (ascii_sum(vehicle.id) * 37 + stage * 97 + surface * 53) % 900
    elapsed = (54000 + surface * 2600 + (100 - vehicle.grip) * 150
               + (100 - vehicle.power) * 110 + vehicle.mass * 80
               + WEATHER_PENALTY[code] + CLASS_PENALTY[vehicle.klass]
               + jitter)
    return Attempt(vehicle.id, stage, weather, elapsed, wear, "finished")
