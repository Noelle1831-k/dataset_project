"""Racing domain entities, constants and integer scoring rules."""

from dataclasses import dataclass, field

MAX_CARS = 256
ALERT_SCORE = 1500
MIN_WEIGHT = 50
MAX_WEIGHT = 100
DEFAULT_WEIGHT = 80

@dataclass
class Car:
    """A drift car and its accumulated competition record."""

    car_id: str
    name: str
    power: int
    grip: int
    weight: int
    runs: int = 0
    total: int = 0
    best: int = 0
    tunes: int = 0
    alert: bool = False

    def clone(self):
        """Return a value copy suitable for a journal snapshot."""
        return Car(self.car_id, self.name, self.power, self.grip, self.weight,
                   self.runs, self.total, self.best, self.tunes, self.alert)

def clamp(value, low, high):
    """Clamp an integer into an inclusive interval."""
    if value < low:
        return low
    if value > high:
        return high
    return value

def drift_score(power, grip, weight, angle, combo, speed):
    """Compute a deterministic non-negative drift score."""
    progress = power * 40 + grip * 35 + speed * 25
    style = angle * 60 + combo * 300 + (MAX_WEIGHT - weight) * 10
    return (progress + style) // 10

def validate_range(fields, key, low, high):
    """Decode a field and enforce its domain interval."""
    from lexer import decode_int, LexError
    value = decode_int(fields[key])
    if value < low or value > high:
        raise LexError("BAD_ARG")
    return value

def build_car(fields):
    """Build a validated, unraced car from REGISTER fields."""
    from lexer import decode_text, LexError
    car_id = decode_text(fields["car"])
    name = decode_text(fields["name"])
    power = validate_range(fields, "power", 0, 100)
    grip = validate_range(fields, "grip", 0, 100)
    weight = validate_range(fields, "weight", MIN_WEIGHT, MAX_WEIGHT)
    if not car_id or not name:
        raise LexError("BAD_ARG")
    return Car(car_id, name, power, grip, weight)

def apply_tune(car, power_delta, grip_delta):
    """Apply clamped tuning deltas and update the car policy counters."""
    car.power = clamp(car.power + power_delta, 0, 100)
    car.grip = clamp(car.grip + grip_delta, 0, 100)
    car.tunes += 1
    return car

def record_run(car, score):
    """Fold one run score into the car record and alert policy."""
    car.runs += 1
    car.total += score
    if score > car.best:
        car.best = score
    if score >= ALERT_SCORE:
        car.alert = True
    return car
