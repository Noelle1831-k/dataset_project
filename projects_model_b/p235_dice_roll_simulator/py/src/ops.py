"""Stateful dice operation engine: INIT, ROLL, EVAL and UNDO policy."""
from domain import DEFAULTS, LIMITS, MAX_ROLLS, REPEAT, advance
from journal import JournalLog
from lexer import collect
from registry import Registry

EVAL_ID = (1, 2147483646)

class OperationEngine:
    """Holds configuration, RNG cursor, live table and undo journal."""

    def __init__(self):
        self.ready = False
        self.cfg = dict(DEFAULTS)
        self.rng = 1
        self.streak = 0
        self.registry = Registry()
        self.journal = JournalLog()

    def init(self, args):
        """Reset all state from optional configuration arguments."""
        values, err = collect(args, LIMITS, {})
        if err is not None:
            return err, []
        cfg = dict(DEFAULTS)
        cfg.update(values)
        self.cfg = cfg
        self.rng = cfg["seed"] if cfg["seed"] > 0 else 1
        self.streak = 0
        self.registry = Registry()
        self.journal = JournalLog()
        self.ready = True
        line = "OK INIT SIDES=%d COUNT=%d SEED=%d THRESH=%d" % (
            cfg["sides"], cfg["count"], cfg["seed"], cfg["threshold"])
        return None, [line]

    def roll(self, args):
        """Execute one or more deterministic dice rolls and apply alerts."""
        if not self.ready:
            return "ERR STATE", []
        values, err = collect(args, {"n": REPEAT}, {"n": 1})
        if err is not None:
            return err, []
        repeats = values["n"]
        if self.registry.size() + repeats > MAX_ROLLS:
            return "ERR RANGE", []
        lines = []
        for _ in range(repeats):
            faces = []
            for _ in range(self.cfg["count"]):
                self.rng, face = advance(self.rng, self.cfg["sides"])
                faces.append(face)
            record = self.registry.insert(faces)
            self.journal.record(record)
            csv = ",".join(str(face) for face in faces)
            lines.append("ROLL ID=%d D=%s SUM=%d SCORE=%d" % (
                record["id"], csv, record["sum"], record["score"]))
            lines.extend(self.check_alert(record))
        return None, lines

    def check_alert(self, record):
        """Threshold policy: report hits and fire on a three-roll streak."""
        if self.cfg["threshold"] <= 0 or record["sum"] < self.cfg["threshold"]:
            self.streak = 0
            return []
        self.streak += 1
        lines = ["ALERT ID=%d SUM=%d" % (record["id"], record["sum"])]
        if self.streak == 3:
            lines.append("ALERT STREAK=3")
        return lines

    def evaluate(self, args):
        """Describe the newest roll or an explicitly addressed roll."""
        if not self.ready:
            return "ERR STATE", []
        if self.registry.size() == 0:
            return "ERR EMPTY", []
        values, err = collect(args, {"id": EVAL_ID}, {})
        if err is not None:
            return err, []
        roll_id = values.get("id", self.journal.last_id())
        record = self.registry.get(roll_id)
        if record is None:
            return "ERR NOT_FOUND", []
        line = ("EVAL ID=%d SUM=%d MIN=%d MAX=%d DISTINCT=%d STRAIGHT=%d "
                "UNIFORM=%d SCORE=%d") % (
                    record["id"], record["sum"], record["min"], record["max"],
                    record["distinct"], record["straight"], record["uniform"],
                    record["score"])
        return None, [line]

    def undo(self, args):
        """Atomically roll back the newest n applied rolls."""
        if not self.ready:
            return "ERR STATE", []
        values, err = collect(args, {"n": REPEAT}, {"n": 1})
        if err is not None:
            return err, []
        amount = values["n"]
        if amount > self.journal.depth():
            return "ERR EMPTY", []
        self.journal.rollback(amount, self.registry)
        self.streak = 0
        return None, ["UNDO N=%d LEFT=%d" % (amount, self.registry.size())]
