"""Stateful race operations and policy gates."""

from domain import (
    MAX_CARS, STATUS_ACTIVE, STATUS_FINISHED, TRACK_LEN, RaceState,
    apply_tick, attack_ready, make_car,
)
from journal import JournalLog
from registry import Registry


class OperationEngine:
    """Coordinates race configuration, cars, physics and undo history."""

    def __init__(self):
        self.race = RaceState()
        self.registry = Registry()
        self.journal = JournalLog()

    def init_race(self, track, laps):
        """Start a clean race and discard prior replay history."""
        self.race = RaceState(initialized=True, track=track, laps=laps)
        self.registry.reset()
        self.journal.clear()
        return "OK INIT track=%s laps=%d" % (track, laps)

    def register(self, car_id, name, power, grip):
        """Create and index a new racer."""
        if not self.race.initialized:
            return "ERR NOT_INIT"
        if self.registry.contains(car_id):
            return "ERR DUPLICATE_CAR"
        if self.registry.count() >= MAX_CARS:
            return "ERR GRID_FULL"
        car = make_car(car_id, name, power, grip)
        self.journal.record(self.race, self.registry)
        self.registry.add(car)
        return "OK REGISTER car=%s" % car_id

    def grid(self, car_id, lane):
        """Assign a registered car to a starting lane."""
        if not self.race.initialized:
            return "ERR NOT_INIT"
        car = self.registry.get(car_id)
        if car is None:
            return "ERR NOT_REGISTERED"
        if car.gridded:
            return "ERR ALREADY_GRIDDED"
        self.journal.record(self.race, self.registry)
        car.gridded = True
        car.lane = lane
        return "OK GRID car=%s lane=%d" % (car_id, lane)

    def step(self, ticks):
        """Advance the deterministic simulation by a bounded tick count."""
        if not self.race.initialized:
            return "ERR NOT_INIT"
        if self.registry.count() == 0:
            return "ERR NO_CARS"
        if self.registry.gridded_count() != self.registry.count():
            return "ERR NOT_READY"
        if self.registry.finished_count() == self.registry.count():
            return "ERR RACE_OVER"
        self.journal.record(self.race, self.registry)
        for _ in range(ticks):
            self.race.tick += 1
            for car in self.registry.all_cars():
                if apply_tick(car, self.race.tick, self.race.laps):
                    self.race.finish_count += 1
                    car.finish_seq = self.race.finish_count
        return "OK STEP n=%d tick=%d finished=%d" % (
            ticks, self.race.tick, self.registry.finished_count())

    def attack(self, attacker_id, target_id):
        """Resolve an energy-priced overtake between nearby cars."""
        if not self.race.initialized:
            return "ERR NOT_INIT"
        attacker = self.registry.get(attacker_id)
        target = self.registry.get(target_id)
        if attacker is None or target is None:
            return "ERR NOT_REGISTERED"
        if attacker_id == target_id or not attacker.gridded:
            return "ERR BAD_TARGET"
        failure = attack_ready(attacker, target)
        if failure is not None:
            return "ERR " + failure
        gap = target.dist - attacker.dist
        self.journal.record(self.race, self.registry)
        attacker.energy -= 15
        attacker.dist += 250
        target.dist = max(0, target.dist - 150)
        line = self.race.laps * TRACK_LEN
        if attacker.dist >= line and attacker.status == STATUS_ACTIVE:
            attacker.dist = line
            attacker.status = STATUS_FINISHED
            attacker.finish_tick = self.race.tick
            self.race.finish_count += 1
            attacker.finish_seq = self.race.finish_count
        return "OK ATTACK car=%s target=%s gap=%d energy=%d" % (
            attacker_id, target_id, gap, attacker.energy)

    def undo(self, steps):
        """Replay the journal backwards by the requested step count."""
        restored, error = self.journal.undo(
            steps, self.race, self.registry)
        if error is not None:
            return "ERR " + error
        self.race = restored
        return "OK UNDO n=%d tick=%d cars=%d" % (
            steps, self.race.tick, self.registry.count())
