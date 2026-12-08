"""Stateful drift operations: session, roster, runs, tuning and rollback."""

from domain import CLASSES, clamp, new_driver, score_run, Session, track_profile, tier_for
from journal import JournalLog
from lexer import LexError, parse_int, parse_unsigned, require_id
from registry import Registry

INT64_MAX = 9223372036854775807


class OperationEngine:
    """Command handlers that mutate the registry through the journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def _commit(self, kind, mutate):
        """Record the pre-state, then run the mutation closure."""
        self.journal.record(kind, self.registry.snapshot())
        mutate()

    def op_init(self, tokens):
        """INIT <track> <surface_grip> — open a drifting session."""
        track_profile(tokens[1])
        grip = parse_unsigned(tokens[2], 0, 1000)

        def mutate():
            self.registry.session = Session(tokens[1], grip)

        self._commit("INIT", mutate)
        return ["OK INIT track=%s grip=%d" % (tokens[1], grip)]

    def op_register(self, tokens):
        """REGISTER <id> <class> <grip> <power> — add a drifter."""
        driver_id = require_id(tokens[1])
        if tokens[2] not in CLASSES:
            raise LexError("ARG")
        grip = parse_unsigned(tokens[3], 0, 1000)
        power = parse_unsigned(tokens[4], 0, 1000)
        driver = new_driver(driver_id, tokens[2], grip, power)
        self._commit("REGISTER", lambda: self.registry.add(driver))
        return ["OK REGISTER id=%s class=%s grip=%d power=%d" % (driver_id, tokens[2], grip, power)]

    def op_run(self, tokens):
        """RUN <id> <sector> <speed> <angle> <taps> — score one drift attempt."""
        driver_id = require_id(tokens[1])
        sector = parse_unsigned(tokens[2], 1, 5)
        speed = parse_unsigned(tokens[3], 0, 400)
        angle = parse_unsigned(tokens[4], 0, 89)
        taps = parse_unsigned(tokens[5], 0, 9)
        if self.registry.session is None:
            raise LexError("NO_SESSION")
        driver = self.registry.get(driver_id)
        score, grade, spin = score_run(driver, self.registry.session, sector, speed, angle, taps)
        if driver.total + score > INT64_MAX:
            raise LexError("OVERFLOW")

        def mutate():
            driver.runs += 1
            driver.total += score
            if score > driver.best:
                driver.best = score
            driver.spins += 1 if spin else 0
            driver.grade = grade

        self._commit("RUN", mutate)
        return ["OK RUN id=%s track=%s sector=%d score=%d grade=%s total=%d spins=%d"
                % (driver_id, self.registry.session.track, sector, score, grade, driver.total, driver.spins)]

    def op_tune(self, tokens):
        """TUNE <id> <grip_delta> <power_delta> — clamped car setup change."""
        driver_id = require_id(tokens[1])
        grip_delta = parse_int(tokens[2], -400, 400)
        power_delta = parse_int(tokens[3], -400, 400)
        driver = self.registry.get(driver_id)
        grip = clamp(driver.grip + grip_delta, 0, 1000)
        power = clamp(driver.power + power_delta, 0, 1000)

        def mutate():
            driver.grip = grip
            driver.power = power

        self._commit("TUNE", mutate)
        return ["OK TUNE id=%s grip=%d power=%d" % (driver_id, grip, power)]

    def op_inspect(self, tokens):
        """INSPECT <id> — read-only driver report."""
        driver = self.registry.get(require_id(tokens[1]))
        return ["DRIVER id=%s class=%s grip=%d power=%d runs=%d total=%d best=%d tier=%s grade=%s spins=%d"
                % (driver.driver_id, driver.car_class, driver.grip, driver.power, driver.runs,
                   driver.total, driver.best, tier_for(driver.total), driver.grade, driver.spins)]

    def op_rollback(self, tokens):
        """ROLLBACK <n> — restore the pre-state of the earliest undone mutation."""
        steps = parse_unsigned(tokens[1], 1, 256)
        actual, snapshot = self.journal.rollback(steps)
        self.registry.restore(snapshot)
        return ["OK ROLLBACK steps=%d runs=%d drivers=%d"
                % (actual, self.registry.total_runs(), self.registry.count())]
