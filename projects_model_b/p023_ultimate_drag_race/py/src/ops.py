"""Stateful drag-race operations, policy rules and alert triggers."""

from domain import MAX_NITRO, Racer, classify, register_run
from lexer import decode_id, decode_int, exact_keys
from metrics import rank_lines, summary
from search import rank


class OperationEngine:
    """Applies validated commands to a registry plus journal context."""

    def __init__(self, registry, journal, state):
        self.registry = registry
        self.journal = journal
        self.state = state

    def _mutate(self):
        self.journal.record(self.registry)

    def init(self, fields):
        """Reset the world and pin the race distance."""
        err = exact_keys(fields, ("track",))
        if err is not None:
            return ["ERR " + err]
        track, err = decode_int(fields["track"], 200, 2000)
        if err is not None:
            return ["ERR " + err]
        self.registry.clear()
        self.journal.clear()
        self.state["track"] = track
        self.state["initialized"] = True
        self._mutate()
        return ["OK INIT track=%d" % track]

    def register(self, fields):
        """Add a car to the garage after tuning bounds checks."""
        err = exact_keys(fields, ("id", "accel", "top", "grip"))
        if err is not None:
            return ["ERR " + err]
        ident, err = decode_id(fields["id"])
        if err is not None:
            return ["ERR " + err]
        accel, err = decode_int(fields["accel"], 1, 100)
        if err is not None:
            return ["ERR " + err]
        top, err = decode_int(fields["top"], 100, 400)
        if err is not None:
            return ["ERR " + err]
        grip, err = decode_int(fields["grip"], 1, 100)
        if err is not None:
            return ["ERR " + err]
        if self.registry.get(ident) is not None:
            return ["ERR DUPLICATE_ID"]
        racer = Racer(ident, accel, top, grip)
        if not self.registry.add(racer):
            return ["ERR CAPACITY"]
        self._mutate()
        return ["OK REGISTER id=%s class=%s" % (ident, classify(accel, top, grip))]

    def loadout(self, fields):
        """Set the nitro bottle count for an existing car."""
        err = exact_keys(fields, ("id", "nitro"))
        if err is not None:
            return ["ERR " + err]
        ident, err = decode_id(fields["id"])
        if err is not None:
            return ["ERR " + err]
        nitro, err = decode_int(fields["nitro"], 0, MAX_NITRO)
        if err is not None:
            return ["ERR " + err]
        racer = self.registry.get(ident)
        if racer is None:
            return ["ERR NOT_FOUND"]
        racer.nitro = nitro
        self._mutate()
        return ["OK LOADOUT id=%s nitro=%d" % (ident, nitro)]

    def run(self, fields):
        """Execute one deterministic pass and emit policy alerts."""
        err = exact_keys(fields, ("id",))
        if err is not None:
            return ["ERR " + err]
        ident, err = decode_id(fields["id"])
        if err is not None:
            return ["ERR " + err]
        racer = self.registry.get(ident)
        if racer is None:
            return ["ERR NOT_FOUND"]
        previous_best = racer.best
        ticks, score = register_run(racer, self.state["track"])
        self._mutate()
        lines = ["OK RUN id=%s ticks=%d score=%d best=%d" % (ident, ticks, score, racer.best)]
        improved = previous_best < 0 or ticks < previous_best
        if improved:
            lines.append("ALERT id=%s kind=RECORD_PACE" % ident)
        elif racer.nitro > 0:
            lines.append("ALERT id=%s kind=NITRO_BURN" % ident)
        return lines

    def rollback(self, fields):
        """Rewind the garage by a number of recorded mutations."""
        err = exact_keys(fields, ("steps",))
        if err is not None:
            return ["ERR " + err]
        steps, err = decode_int(fields["steps"], 1, 64)
        if err is not None:
            return ["ERR " + err]
        if not self.journal.rollback(self.registry, steps):
            return ["ERR ROLLBACK_EMPTY"]
        return ["OK ROLLBACK steps=%d racers=%d" % (steps, self.registry.count())]

    def leaderboard(self, fields):
        """Filter, rank and summarize the best runs in the garage."""
        err = exact_keys(fields, (), ("limit", "min_top"))
        if err is not None:
            return ["ERR " + err]
        limit, err = decode_int(fields.get("limit", "10"), 1, 64)
        if err is not None:
            return ["ERR " + err]
        min_top = None
        if "min_top" in fields:
            min_top, err = decode_int(fields["min_top"], 100, 400)
            if err is not None:
                return ["ERR " + err]
        ranked = rank(self.registry.racers(), limit, min_top)
        if not ranked:
            return ["ERR EMPTY"]
        return [summary(ranked)] + rank_lines(ranked)

    def execute(self, command, fields):
        """Branch on a validated command name."""
        if command == "INIT":
            return self.init(fields)
        if command == "REGISTER":
            return self.register(fields)
        if command == "LOADOUT":
            return self.loadout(fields)
        if command == "RUN":
            return self.run(fields)
        if command == "ROLLBACK":
            return self.rollback(fields)
        if command == "LEADERBOARD":
            return self.leaderboard(fields)
        return ["ERR UNKNOWN_CMD"]
