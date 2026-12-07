"""Stateful race operations, tuning policy and threshold alerts."""

from lexer import Fault, int_in, require_keys
from domain import build_car, build_result, apply_result, SPEED_MIN, SPEED_MAX, GRIP_MIN, GRIP_MAX

REGISTER_KEYS = ("car", "speed", "accel", "grip")
TUNE_KEYS = ("car", "speed", "grip", "repair")
RACE_KEYS = ("car", "track", "mode")


def assess(car):
    """Return the highest-priority operational alert for a car."""
    if car.retired():
        return "retired"
    if car.damage >= 70:
        return "critical"
    if car.speed >= 360:
        return "overspeed"
    if car.grip <= 20:
        return "unstable"
    return "clear"


class OperationEngine:
    """Apply validated mutations to a repository and its journal."""

    def __init__(self, repository, journal):
        self.repo = repository
        self.journal = journal

    def register(self, args):
        require_keys(args, REGISTER_KEYS)
        car = build_car(args)
        if self.repo.find(car.car_id) is not None:
            raise Fault("DUP")
        self.repo.register(car)
        self.journal.record("REGISTER", car.car_id, None, 0)
        return ["OK REGISTER car=%s" % car.car_id]

    def tune(self, args):
        require_keys(args, ("car",), ("speed", "grip", "repair"))
        car = self.repo.get(args["car"])
        if not any(key in args for key in ("speed", "grip", "repair")):
            raise Fault("ARG")
        old = car.snapshot_copy()
        dspeed = int_in(args["speed"], -40, 40) if "speed" in args else 0
        dgrip = int_in(args["grip"], -40, 40) if "grip" in args else 0
        repair = int_in(args["repair"], 0, 40) if "repair" in args else 0
        new_speed = car.speed + dspeed
        new_grip = car.grip + dgrip
        if new_speed < SPEED_MIN or new_speed > SPEED_MAX:
            raise Fault("RANGE")
        if new_grip < GRIP_MIN or new_grip > GRIP_MAX:
            raise Fault("RANGE")
        if dspeed == 0 and dgrip == 0 and repair == 0:
            raise Fault("NOOP")
        car.speed = new_speed
        car.grip = new_grip
        car.damage = max(0, car.damage - repair)
        car.tune += 1
        self.journal.record("TUNE", car.car_id, old, self.repo.result_count())
        return ["OK TUNE car=%s speed=%d grip=%d damage=%d tune=%d alert=%s"
                % (car.car_id, car.speed, car.grip, car.damage, car.tune, assess(car))]

    def race(self, args):
        require_keys(args, RACE_KEYS)
        car = self.repo.get(args["car"])
        result, new_damage = build_result(car, args["track"], args["mode"])
        if self.repo.result_count() >= 256:
            raise Fault("LIMIT")
        old = car.snapshot_copy()
        apply_result(car, result, new_damage)
        self.repo.append_result(result)
        self.journal.record("RACE", car.car_id, old, self.repo.result_count() - 1)
        return ["OK RACE car=%s track=%s mode=%s points=%d ticks=%d damage=%d total=%d "
                "status=%s alert=%s" % (car.car_id, result.track, result.mode, result.points,
                result.ticks, result.damage, car.points, result.status, assess(car))]
