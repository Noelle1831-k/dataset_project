"""Stateful catalog operations, policy rules and threshold checks."""

from domain import (GUESTS_MAX, build_experience, validate_update)
from journal import JournalLog
from lexer import (ID_ALPHABET, LexError, field_map, parse_range, parse_word)
from registry import Repository


def require_keys(values, keys):
    """Enforce an exact key set, rejecting unknown and missing assignments."""
    for key in values:
        if key not in keys:
            raise LexError("EXTRA_ARG")
    for key in keys:
        if key not in values:
            raise LexError("BAD_FIELD")


def require_optional(values, keys):
    """Allow a subset of known keys but reject anything outside the table."""
    for key in values:
        if key not in keys:
            raise LexError("EXTRA_ARG")


def read_ident(values):
    """Decode the mandatory id field into a canonical identifier token."""
    return parse_word(values["id"], 1, 32, ID_ALPHABET, "BAD_ID")


class OperationEngine:
    """Applies mutations to the repository and journals every state change."""

    def __init__(self):
        self.repo = Repository()
        self.journal = JournalLog()
        self._handlers = {
            "REGISTER": self.register,
            "UPDATE": self.update,
            "REMOVE": self.remove,
            "BOOK": self.book,
            "REVIEW": self.review,
            "ROLLBACK": self.rollback,
        }

    def handles(self, command):
        """Report whether a mutation command is owned by this engine."""
        return command in self._handlers

    def execute(self, command, fields):
        """Run one mutation command and return its output lines."""
        return self._handlers[command](fields)

    def get(self, ident):
        """Resolve an entity or raise the not-found protocol error."""
        exp = self.repo.get(ident)
        if exp is None:
            raise LexError("NOT_FOUND")
        return exp

    def register(self, fields):
        """Create a unique catalog entry and journal the creation."""
        values = field_map(fields)
        exp = build_experience(values)
        if self.repo.has(exp.ident):
            raise LexError("DUP_ID")
        self.repo.add(exp)
        self.journal.record("REGISTER", exp.ident)
        return ["OK REGISTER id=%s" % exp.ident]

    def update(self, fields):
        """Patch mutable fields after validating every assignment first."""
        values = field_map(fields)
        require_optional(values, ("id", "cost", "slots", "status", "duration"))
        if "id" not in values:
            raise LexError("BAD_FIELD")
        ident = read_ident(values)
        exp = self.get(ident)
        if len(values) == 1:
            raise LexError("NO_FIELDS")
        parsed = {}
        for key in values:
            if key != "id":
                parsed[key] = validate_update(key, values[key])
        before = (exp.cost, exp.slots, exp.status, exp.duration)
        for key in parsed:
            setattr(exp, key, parsed[key])
        self.journal.record("UPDATE", ident, before)
        return ["OK UPDATE id=%s" % ident]

    def remove(self, fields):
        """Delete an entry while retaining a full snapshot in the journal."""
        values = field_map(fields)
        require_keys(values, ("id",))
        ident = read_ident(values)
        exp = self.get(ident)
        snapshot = exp.snapshot()
        self.repo.remove(ident)
        self.journal.record("REMOVE", ident, snapshot)
        return ["OK REMOVE id=%s" % ident]

    def book(self, fields):
        """Reserve slots for a guest party with capacity and status checks."""
        values = field_map(fields)
        require_keys(values, ("id", "guests"))
        ident = read_ident(values)
        guests = parse_range(values["guests"], 1, GUESTS_MAX)
        exp = self.get(ident)
        if not exp.is_active():
            raise LexError("PAUSED")
        if exp.slots < guests:
            raise LexError("NO_SLOTS")
        total = exp.apply_booking(guests)
        self.journal.record("BOOK", ident, {"guests": guests, "total": total})
        return ["OK BOOK id=%s guests=%d total=%d left=%d" % (ident, guests, total, exp.slots)]

    def review(self, fields):
        """Attach a 1..5 rating and report the recomputed basis-point average."""
        values = field_map(fields)
        require_keys(values, ("id", "rating"))
        ident = read_ident(values)
        rating = parse_range(values["rating"], 1, 5)
        exp = self.get(ident)
        average = exp.add_review(rating)
        self.journal.record("REVIEW", ident, rating)
        return ["OK REVIEW id=%s rating_bp=%d reviews=%d" % (ident, average, exp.rating_count)]

    def rollback(self, fields):
        """Replay inverse mutations for the requested history depth."""
        values = field_map(fields)
        require_optional(values, ("n",))
        count = 1
        if "n" in values:
            count = parse_range(values["n"], 1, 100)
        undone = self.journal.undo(self.repo, count)
        if undone < 0:
            raise LexError("NO_HISTORY")
        return ["OK ROLLBACK undone=%d remaining=%d" % (undone, self.journal.depth())]
