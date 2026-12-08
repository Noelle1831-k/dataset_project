"""Stateful scenario operations and rule enforcement."""
try:
    from .domain import INIT_KEYS, build_challenge, is_finished
    from .lexer import decode_choice, decode_id, decode_int, require_fields
except ImportError:
    from domain import INIT_KEYS, build_challenge, is_finished
    from lexer import decode_choice, decode_id, decode_int, require_fields

class OperationEngine:
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def init(self, fields):
        if not require_fields(fields, INIT_KEYS):
            return "BAD_ARG", None
        cid = decode_id(fields["id"])
        difficulty = decode_choice(fields["difficulty"], ("easy", "normal", "hard"))
        size = decode_int(fields["size"], 4, 12)
        energy = decode_int(fields["energy"], 0, 100)
        limit = decode_int(fields["limit"], 1, 200)
        target = decode_int(fields["target"], 1, 10000)
        values = (cid, difficulty, size, energy, limit, target)
        if any(value is None for value in values):
            return "BAD_ARG", None
        challenge = build_challenge(values)
        if challenge is None or not self.registry.add(challenge):
            return "BAD_ARG", None
        return "OK", challenge

    def move(self, fields):
        if not require_fields(fields, ("id", "points", "cost")):
            return "BAD_ARG", None
        cid = decode_id(fields["id"])
        points = decode_int(fields["points"], 0, 1000)
        cost = decode_int(fields["cost"], 0, 100)
        if cid is None or points is None or cost is None:
            return "BAD_ARG", None
        challenge = self.registry.get(cid)
        if challenge is None:
            return "NOT_FOUND", None
        if is_finished(challenge):
            return "STATE", None
        if cost > challenge.energy:
            return "ENERGY", None
        if challenge.moves + 1 > challenge.limit:
            return "LIMIT", None
        self.journal.record(cid, challenge.snapshot())
        challenge.moves += 1
        challenge.energy -= cost
        challenge.score += points
        if challenge.score >= challenge.target:
            challenge.status = "completed"
        elif challenge.energy == 0 or challenge.moves == challenge.limit:
            challenge.status = "failed"
        return "OK", challenge

    def undo(self, fields):
        if not require_fields(fields, ("id",)):
            return "BAD_ARG", None
        cid = decode_id(fields["id"])
        if cid is None:
            return "BAD_ARG", None
        challenge = self.registry.get(cid)
        if challenge is None:
            return "NOT_FOUND", None
        snapshot = self.journal.rollback(cid)
        if snapshot is None:
            return "EMPTY", None
        challenge.restore(snapshot)
        return "OK", challenge
