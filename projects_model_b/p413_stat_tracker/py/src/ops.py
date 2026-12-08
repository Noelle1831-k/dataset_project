"""Stateful mutation operations and domain policy enforcement."""

from domain import STAT_MAX, score_of
from lexer import ParseError, check_keys, parse_uint, validate_id, validate_name
from lexer import validate_role, validate_sport


class OperationEngine:
    """Applies validated mutations while coordinating journal snapshots."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        """Create a new zero-stat player and emit its canonical status line."""
        check_keys(args, {"id", "name", "sport", "role"})
        for key in ("id", "name", "sport", "role"):
            if key not in args:
                raise ParseError("BAD_ARG")
        pid = validate_id(args["id"])
        name = validate_name(args["name"])
        sport = validate_sport(args["sport"])
        role = validate_role(args["role"])
        if self.registry.get(pid) is not None:
            raise ParseError("DUPLICATE_ID")
        self.journal.record("REGISTER", self.registry)
        from domain import make_player
        self.registry.add(make_player(pid, name, sport, role))
        return ["OK REGISTER id=%s name=%s sport=%s role=%s score=0" %
                (pid, name, sport, role)]

    def update(self, args):
        """Mutate name and/or role, rejecting empty or oversized payloads."""
        check_keys(args, {"id", "name", "role"})
        if "id" not in args:
            raise ParseError("BAD_ARG")
        pid = validate_id(args["id"])
        if "name" not in args and "role" not in args:
            raise ParseError("BAD_ARG")
        player = self.registry.get(pid)
        if player is None:
            raise ParseError("NOT_FOUND")
        name = player.name if "name" not in args else validate_name(args["name"])
        role = player.role if "role" not in args else validate_role(args["role"])
        self.journal.record("UPDATE", self.registry)
        player.name = name
        player.role = role
        return ["OK UPDATE id=%s name=%s role=%s" % (pid, name, role)]

    def record(self, args):
        """Increment counters atomically after checking all new totals."""
        check_keys(args, {"id", "goals", "assists", "saves"})
        if "id" not in args:
            raise ParseError("BAD_ARG")
        pid = validate_id(args["id"])
        player = self.registry.get(pid)
        if player is None:
            raise ParseError("NOT_FOUND")
        deltas = {}
        for key in ("goals", "assists", "saves"):
            deltas[key] = 0 if key not in args else parse_uint(args[key])
        if not any(value > 0 for value in deltas.values()):
            raise ParseError("BAD_ARG")
        for key, delta in deltas.items():
            if getattr(player, key) + delta > STAT_MAX:
                raise ParseError("STAT_OVERFLOW")
        self.journal.record("RECORD", self.registry)
        for key, delta in deltas.items():
            setattr(player, key, getattr(player, key) + delta)
        return ["OK RECORD id=%s goals=%d assists=%d saves=%d score=%d" %
                (pid, player.goals, player.assists, player.saves, score_of(player))]

    def remove(self, args):
        """Delete an existing player after taking an undo snapshot."""
        check_keys(args, {"id"})
        if "id" not in args:
            raise ParseError("BAD_ARG")
        pid = validate_id(args["id"])
        if self.registry.get(pid) is None:
            raise ParseError("NOT_FOUND")
        self.journal.record("REMOVE", self.registry)
        self.registry.remove(pid)
        return ["OK REMOVE id=%s" % pid]

    def rollback(self, args):
        """Undo one or more successful mutations in a single replay step."""
        check_keys(args, {"steps"})
        steps = 1 if "steps" not in args else parse_uint(args["steps"], 10_000)
        result = self.journal.rollback(steps, self.registry)
        if result is None:
            raise ParseError("ROLLBACK_RANGE")
        seq, count = result
        return ["OK ROLLBACK steps=%d seq=%d players=%d" % (steps, seq, count)]
