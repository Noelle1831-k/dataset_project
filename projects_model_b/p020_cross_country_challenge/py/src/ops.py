"""Stateful mutations: registration, tuning and stage runs with policy gates."""

from domain import build_vehicle, race_time
from lexer import (BAD_ARG, DUP, EMPTY, LIMIT, NOT_FOUND, check_arity, parse_int,
                   is_valid_id)

MAX_DELTA = 50


class OperationEngine:
    """Applies rig mutations and records a journal pre-image for each one."""

    def __init__(self, repo, journal):
        self.repo = repo
        self.journal = journal

    def register(self, line):
        """REGISTER vid class power grip durability."""
        err = check_arity(line, 5)
        if err is not None:
            return [err]
        vid = line.args[0]
        cls = line.args[1].lower()
        if not is_valid_id(vid):
            return [BAD_ARG]
        if self.repo.at_limit():
            return [LIMIT]
        if self.repo.get(vid) is not None:
            return [DUP]
        power, err = parse_int(line.args[2], 0, 100)
        if err is not None:
            return [err]
        grip, err = parse_int(line.args[3], 0, 100)
        if err is not None:
            return [err]
        durability, err = parse_int(line.args[4], 0, 100)
        if err is not None:
            return [err]
        vehicle, err = build_vehicle(vid, cls, power, grip, durability)
        if err is not None:
            return [err]
        self.journal.record("REGISTER", self.repo.snapshot())
        self.repo.add(vehicle)
        return ["OK REGISTER vid=%s class=%s power=%d grip=%d durability=%d"
                % (vid, cls, power, grip, durability)]

    def tune(self, line):
        """TUNE vid power_delta grip_delta, clamped to the 0..100 band."""
        err = check_arity(line, 3)
        if err is not None:
            return [err]
        vid = line.args[0]
        vehicle = self.repo.get(vid)
        if vehicle is None:
            return [NOT_FOUND]
        dp, err = parse_int(line.args[1], -MAX_DELTA, MAX_DELTA)
        if err is not None:
            return [err]
        dg, err = parse_int(line.args[2], -MAX_DELTA, MAX_DELTA)
        if err is not None:
            return [err]
        self.journal.record("TUNE", self.repo.snapshot())
        power = _band(vehicle.power + dp)
        grip = _band(vehicle.grip + dg)
        self.repo.tuned(vid, power, grip)
        return ["OK TUNE vid=%s power=%d grip=%d" % (vid, power, grip)]

    def run(self, line):
        """RUN vid stage -> deterministic time and improved-best flag."""
        err = check_arity(line, 2)
        if err is not None:
            return [err]
        vid = line.args[0]
        stage = line.args[1].lower()
        vehicle = self.repo.get(vid)
        if vehicle is None:
            return [NOT_FOUND]
        if self.repo.result_limit():
            return [LIMIT]
        time = race_time(vehicle, stage)
        if time is None:
            return [BAD_ARG]
        previous = self.repo.best_time(vid, stage)
        improved = previous is None or time < previous
        self.journal.record("RUN", self.repo.snapshot())
        self.repo.add_result(vid, stage, time)
        return ["OK RUN vid=%s stage=%s time=%d best=%d"
                % (vid, stage, time, 1 if improved else 0)]

    def rollback(self, line):
        """ROLLBACK n -> replay the journal backwards by n transactions."""
        err = check_arity(line, 1)
        if err is not None:
            return [err]
        count, err = parse_int(line.args[0], 1, 1000)
        if err is not None:
            return [err]
        reverted, err = self.journal.revert(self.repo, count)
        if err is not None:
            return [EMPTY]
        return ["OK ROLLBACK reverted=%d journal=%d" % (reverted, self.journal.size())]


def _band(value):
    """Clamp a tuned attribute into the legal 0..100 band."""
    if value < 0:
        return 0
    if value > 100:
        return 100
    return value
