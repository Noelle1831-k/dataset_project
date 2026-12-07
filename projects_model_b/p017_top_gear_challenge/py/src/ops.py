"""Stateful race operations: setup, registration, driving, undo and scoring."""

from lexer import (SyntaxFault, require_keys, reject_unknown,
                   decode_int, decode_word, decode_choice, decode_id)
from domain import (Car, MODE_NAMES, STATUS_FINISHED, STATUS_OUT_OF_FUEL,
                    STATUS_TIMEOUT, STATUS_WORN, mode_of)
from journal import JournalLog
from registry import Registry
import metrics


class OperationEngine:
    """Coordinates the registry policy rules with the rollback journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def init(self, fields):
        reject_unknown(fields, ("track", "laps", "limit"))
        track = decode_word(fields, "track", 1, 24, "monza")
        laps = decode_int(fields, "laps", 1, 9, 3)
        limit = decode_int(fields, "limit", 50, 20000, 900)
        self.registry.reset(track, laps, limit)
        self.journal.clear()
        return ["OK INIT track=%s laps=%d limit=%d target=%d"
                % (track, laps, limit, self.registry.session.target_distance())]

    def register(self, fields):
        reject_unknown(fields, ("id", "name", "speed", "grip", "fuel"))
        require_keys(fields, ("id", "name", "speed", "grip", "fuel"))
        cid = decode_id(fields, "id", 1, 16)
        name = decode_word(fields, "name", 1, 16)
        speed = decode_int(fields, "speed", 10, 400)
        grip = decode_int(fields, "grip", 0, 100)
        fuel = decode_int(fields, "fuel", 10, 999)
        if not self.registry.has_session():
            raise SyntaxFault("STATE")
        if self.registry.find(cid) is not None:
            raise SyntaxFault("DUP")
        car = Car(cid, name, speed, grip, fuel)
        self.registry.add(car)
        return ["OK REGISTER id=%s speed=%d grip=%d fuel=%d"
                % (cid, speed, grip, fuel)]

    def move(self, fields):
        reject_unknown(fields, ("id", "dist", "mode"))
        require_keys(fields, ("id", "dist"))
        cid = decode_id(fields, "id", 1, 16)
        dist = decode_int(fields, "dist", 1, 500)
        mode = decode_choice(fields, "mode", MODE_NAMES, "normal")
        if not self.registry.has_session():
            raise SyntaxFault("STATE")
        car = self.registry.find(cid)
        if car is None:
            raise SyntaxFault("NOTFOUND")
        if not car.active():
            raise SyntaxFault("STATE")
        table = mode_of(mode)
        cap = car.speed * table["mult"] // 100
        actual = dist if dist < cap else cap
        fuel_cost = actual * table["fuel_num"] // 10
        if car.fuel < fuel_cost:
            car.status = STATUS_OUT_OF_FUEL
            raise SyntaxFault("FUEL")
        wear_total = car.wear + actual // table["wear_div"]
        if wear_total >= 100:
            car.wear = 100
            car.status = STATUS_WORN
            raise SyntaxFault("WORN")
        snap = car.snapshot()
        self.journal.push(snap)
        ticks_added = actual * 100 // car.speed + (100 - car.grip) // 5 + table["lat"]
        car.dist += actual
        car.ticks += ticks_added
        car.fuel -= fuel_cost
        car.wear = wear_total
        car.moves += 1
        if actual == cap:
            car.bonus += table["bonus"]
        bands = car.dist // 250 - snap[1] // 250
        if bands > 0:
            car.bonus += bands * 25
        session = self.registry.session
        if car.dist >= session.target_distance():
            car.status = STATUS_FINISHED if car.ticks <= session.limit else STATUS_TIMEOUT
        session.moves += 1
        return ["OK MOVE id=%s dist=%d ticks=%d fuel=%d wear=%d bonus=%d status=%s"
                % (car.cid, actual, ticks_added, car.fuel, car.wear,
                   car.bonus, car.status)]

    def undo(self, fields):
        reject_unknown(fields, ("n",))
        count = decode_int(fields, "n", 1, 100, 1)
        if not self.registry.has_session():
            raise SyntaxFault("STATE")
        picked = self.journal.take_back(count)
        if picked is None:
            raise SyntaxFault("RANGE")
        restored = 0
        for snap in picked:
            car = self.registry.find(snap[0])
            if car is not None:
                car.restore(snap)
                restored += 1
        self.registry.session.undos += 1
        return ["OK UNDO n=%d restored=%d" % (count, restored)]

    def score(self, fields):
        reject_unknown(fields, ("id",))
        require_keys(fields, ("id",))
        cid = decode_id(fields, "id", 1, 16)
        if not self.registry.has_session():
            raise SyntaxFault("STATE")
        car = self.registry.find(cid)
        if car is None:
            raise SyntaxFault("NOTFOUND")
        if car.moves == 0:
            raise SyntaxFault("EMPTY")
        value = metrics.score_of(car, self.registry.session)
        return ["OK SCORE id=%s score=%d dist=%d ticks=%d bonus=%d wear=%d"
                % (car.cid, value, car.dist, car.ticks, car.bonus, car.wear)]

    def state(self, fields):
        reject_unknown(fields, ())
        if not self.registry.has_session():
            raise SyntaxFault("STATE")
        return metrics.snapshot_lines(self.registry)
