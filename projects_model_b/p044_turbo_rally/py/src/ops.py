"""Stateful rally operations, policy checks and mutation sequencing."""

from lexer import LexError, decode_id, decode_int, decode_name, require
from domain import Vehicle, valid_class, valid_weather, simulate

REG_KEYS = {"id", "name", "class", "grip", "power", "mass", "durability"}
TUNE_KEYS = {"id", "grip", "power", "mass", "durability"}
RUN_KEYS = {"id", "stage", "weather", "surface"}
ATTRS = ("grip", "power", "mass", "durability")


def _need(params, key):
    if key not in params:
        raise LexError("SYNTAX")
    return params[key]


def _reject_extra(params, allowed):
    for key in params:
        if key not in allowed:
            raise LexError("BAD_KEY")


class OperationEngine:
    """Executes validated commands against a registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, params):
        _reject_extra(params, REG_KEYS)
        ident = decode_id(require(params, "id"))
        if self.registry.get(ident) is not None:
            raise LexError("DUP_ID")
        name = decode_name(params.get("name", ident))
        try:
            klass = valid_class(params.get("class", "rally"))
        except ValueError:
            raise LexError("BAD_CLASS")
        grip = decode_int(params.get("grip", "60"), 0, 100)
        power = decode_int(params.get("power", "65"), 0, 100)
        mass = decode_int(params.get("mass", "45"), 10, 100)
        durability = decode_int(params.get("durability", "70"), 1, 100)
        vehicle = Vehicle(ident, name, klass, grip, power, mass, durability)
        self.journal.capture("REGISTER")
        self.registry.add(vehicle)
        return ["OK REGISTER id=%s class=%s" % (ident, klass)]

    def tune(self, params):
        _reject_extra(params, TUNE_KEYS)
        ident = decode_id(require(params, "id"))
        car = self.registry.get(ident)
        if car is None:
            raise LexError("UNKNOWN_ID")
        changes = {}
        for key in ATTRS:
            if key in params:
                changes[key] = decode_int(params[key], -100, 100)
        if not changes:
            raise LexError("SYNTAX")
        proposed = {}
        for key in ATTRS:
            proposed[key] = getattr(car, key) + changes.get(key, 0)
        bounds = {"grip": (0, 100), "power": (0, 100),
                  "mass": (10, 100), "durability": (1, 100)}
        for key, value in proposed.items():
            low, high = bounds[key]
            if value < low or value > high:
                raise LexError("BAD_VALUE")
        self.journal.capture("TUNE")
        for key, value in proposed.items():
            setattr(car, key, value)
        car.tunes += 1
        return ["OK TUNE id=%s grip=%d power=%d mass=%d durability=%d tunes=%d"
                % (car.id, car.grip, car.power, car.mass, car.durability,
                   car.tunes)]

    def run(self, params):
        _reject_extra(params, RUN_KEYS)
        ident = decode_id(require(params, "id"))
        car = self.registry.get(ident)
        if car is None:
            raise LexError("UNKNOWN_ID")
        stage = decode_int(_need(params, "stage"), 1, 12)
        surface = decode_int(_need(params, "surface"), 1, 5)
        try:
            weather = valid_weather(_need(params, "weather"))
        except ValueError:
            raise LexError("BAD_WEATHER")
        attempt = simulate(car, stage, weather, surface)
        self.journal.capture("RUN")
        self.registry.append_result(attempt)
        return ["OK RUN id=%s stage=%d weather=%s status=%s time_ms=%d wear=%d"
                % (attempt.id, stage, weather, attempt.status,
                   attempt.time_ms, attempt.wear)]

    def rollback(self, params):
        if set(params.keys()) != {"n"}:
            raise LexError("BAD_KEY")
        steps = decode_int(_need(params, "n"), 1, 256)
        ok, depth = self.journal.rollback(steps)
        if not ok:
            raise LexError("EMPTY")
        return ["OK ROLLBACK depth=%d" % depth]
