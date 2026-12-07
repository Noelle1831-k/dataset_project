"""Stateful commands, policy validation, and journal integration."""

from lexer import bounded_int, parse_int, split_kv, valid_atom
from domain import MAX_REPS, MAX_SCORE, build_skill
from registry import Repository
from journal import Journal
from metrics import mastery_bp


class OperationEngine:
    """Apply mutating training operations to one repository."""

    def __init__(self):
        self.reg = Repository()
        self.journal = Journal()

    def _counts(self):
        return self.reg.count()

    def register(self, tokens):
        kv = split_kv(tokens)
        if kv is None or set(kv) != {"id", "name", "sport", "level", "target"}:
            return ["ERR SYNTAX"]
        level = bounded_int(kv["level"], 1, 5)
        target = bounded_int(kv["target"], 1, 100000)
        if level is None or target is None or not all(valid_atom(kv[k]) for k in ("id", "name", "sport")):
            return ["ERR ARG"]
        if self.reg.get(kv["id"]) is not None:
            return ["ERR EXISTS"]
        try:
            record = build_skill(kv["id"], kv["name"], kv["sport"], level, target)
        except ValueError:
            return ["ERR ARG"]
        self.journal.record(self.reg.snapshot())
        self.reg.add(record)
        return ["OK REGISTERED " + record.sid]

    def log(self, tokens):
        kv = split_kv(tokens)
        if kv is None or set(kv) != {"id", "reps", "score"}:
            return ["ERR SYNTAX"]
        reps = bounded_int(kv["reps"], 1, MAX_REPS)
        score = bounded_int(kv["score"], 0, MAX_SCORE)
        if reps is None or score is None:
            return ["ERR ARG"]
        record = self.reg.get(kv["id"])
        if record is None:
            return ["ERR NOT_FOUND"]
        self.journal.record(self.reg.snapshot())
        record.reps += reps
        record.sessions += 1
        record.best = max(record.best, score)
        record.last = score
        return ["OK LOGGED " + record.sid + " mastery=" + str(mastery_bp(record))]

    def update(self, tokens):
        kv = split_kv(tokens)
        if kv is None or "id" not in kv or not set(kv).issubset({"id", "target", "level"}):
            return ["ERR SYNTAX"]
        if set(kv) == {"id"}:
            return ["ERR ARG"]
        level = 3
        target = 1
        has_level = "level" in kv
        has_target = "target" in kv
        if has_level:
            level = bounded_int(kv["level"], 1, 5)
            if level is None:
                return ["ERR ARG"]
        if has_target:
            target = bounded_int(kv["target"], 1, 100000)
            if target is None:
                return ["ERR ARG"]
        record = self.reg.get(kv["id"])
        if record is None:
            return ["ERR NOT_FOUND"]
        self.journal.record(self.reg.snapshot())
        if has_level:
            record.level = level
        if has_target:
            record.target = target
        return ["OK UPDATED " + record.sid]

    def remove(self, tokens):
        kv = split_kv(tokens)
        if kv is None or set(kv) != {"id"}:
            return ["ERR SYNTAX"]
        if self.reg.get(kv["id"]) is None:
            return ["ERR NOT_FOUND"]
        self.journal.record(self.reg.snapshot())
        self.reg.remove(kv["id"])
        return ["OK REMOVED " + kv["id"]]

    def rollback(self, tokens):
        if not tokens:
            steps = 1
        else:
            kv = split_kv(tokens)
            if kv is None or set(kv) != {"steps"}:
                return ["ERR SYNTAX"]
            steps = bounded_int(kv["steps"], 1, 1000)
            if steps is None:
                return ["ERR ARG"]
        state = self.journal.undo(steps)
        if state is None:
            return ["ERR EMPTY"]
        self.reg.restore(state)
        return ["OK ROLLBACK " + str(steps)]
