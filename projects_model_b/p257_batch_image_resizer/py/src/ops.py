"""Stateful command engine tying policy, repository and journal together."""

from domain import MAX_DIM, build_record, compute_resize
from journal import JournalLog
from lexer import COMMANDS, FORMATS, decode_enum, decode_int, valid_id
from metrics import render_report
from registry import Repository
from search import filter_records, leaderboard

ERR_SYNTAX = "ERR BAD_SYNTAX"
ERR_ARG = "ERR BAD_ARG"
ERR_DUP = "ERR DUP_ID"
ERR_MISSING = "ERR NOT_FOUND"
ERR_RANGE = "ERR RANGE"


class OperationEngine:
    """Command dispatcher with atomic mutations and undo support."""

    def __init__(self):
        self.repo = Repository()
        self.journal = JournalLog()
        self.handlers = {
            "REGISTER": self.register,
            "RESIZE": self.resize,
            "REMOVE": self.remove,
            "ROLLBACK": self.rollback,
            "FILTER": self.filter_jobs,
            "LEADERBOARD": self.rank,
            "REPORT": self.report,
        }

    def execute(self, tokens):
        """Execute one tokenized command and return its output line."""
        if not tokens:
            return ""
        handler = self.handlers.get(tokens[0])
        if handler is None:
            return "ERR UNKNOWN_CMD"
        try:
            return handler(tokens)
        except (ValueError, TypeError, IndexError):
            return ERR_ARG

    def register(self, tokens):
        """Validate and insert a new image job."""
        if len(tokens) != 6 or not valid_id(tokens[1]):
            return ERR_ARG
        width = decode_int(tokens[2], 1, MAX_DIM)
        height = decode_int(tokens[3], 1, MAX_DIM)
        fmt = decode_enum(tokens[4], FORMATS)
        mode = decode_enum(tokens[5], ("FIT", "CROP", "STRETCH"))
        if width is None or height is None or fmt is None or mode is None:
            return ERR_ARG
        if self.repo.get(tokens[1]) is not None:
            return ERR_DUP
        record = build_record(tokens[1], width, height, fmt, mode)
        self.journal.record("REGISTER", self.repo)
        self.repo.add(record)
        return "OK REGISTER " + tokens[1]

    def resize(self, tokens):
        """Apply a resize request using the record's stored mode."""
        if len(tokens) != 4:
            return ERR_SYNTAX
        record = self.repo.get(tokens[1])
        if record is None:
            return ERR_MISSING
        target_w = decode_int(tokens[2], 1, MAX_DIM)
        target_h = decode_int(tokens[3], 1, MAX_DIM)
        if target_w is None or target_h is None:
            return ERR_ARG
        out_w, out_h = compute_resize(record, target_w, target_h)
        self.journal.record("RESIZE", self.repo)
        record.out_w, record.out_h, record.resized = out_w, out_h, True
        return "OK RESIZE %s %d %d" % (record.ident, out_w, out_h)

    def remove(self, tokens):
        """Delete one registered job with a recoverable snapshot."""
        if len(tokens) != 2:
            return ERR_SYNTAX
        if self.repo.get(tokens[1]) is None:
            return ERR_MISSING
        self.journal.record("REMOVE", self.repo)
        self.repo.remove(tokens[1])
        return "OK REMOVE " + tokens[1]

    def rollback(self, tokens):
        """Rewind the requested number of successful mutations."""
        if len(tokens) != 2:
            return ERR_SYNTAX
        steps = decode_int(tokens[1], 0, 512)
        if steps is None:
            return ERR_ARG
        if not self.journal.rewind(self.repo, steps):
            return ERR_RANGE
        return "OK ROLLBACK %d" % steps

    def filter_jobs(self, tokens):
        """List matching jobs ordered by effective area and identifier."""
        if len(tokens) != 4:
            return ERR_SYNTAX
        fmt = decode_enum(tokens[1], FORMATS + ("ANY",))
        min_w = decode_int(tokens[2], 0, MAX_DIM)
        min_h = decode_int(tokens[3], 0, MAX_DIM)
        if fmt is None or min_w is None or min_h is None:
            return ERR_ARG
        rows = filter_records(self.repo.values(), fmt, min_w, min_h)
        return "OK FILTER %d%s" % (len(rows), "".join(" " + row.ident for row in rows))

    def rank(self, tokens):
        """Return the top-k effective-area leaderboard."""
        if len(tokens) != 2:
            return ERR_SYNTAX
        limit = decode_int(tokens[1], 1, 100)
        if limit is None:
            return ERR_ARG
        rows = leaderboard(self.repo.values(), limit)
        body = "".join(" %s:%d" % (row.ident, row.area()) for row in rows)
        return "OK LEADERBOARD %d%s" % (len(rows), body)

    def report(self, tokens):
        """Emit aggregate metrics over the current repository."""
        if len(tokens) != 1:
            return ERR_SYNTAX
        return render_report(self.repo.values(), self.repo.resized_count())
