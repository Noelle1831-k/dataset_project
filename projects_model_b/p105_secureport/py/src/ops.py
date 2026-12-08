"""Stateful SecurePort command policies and mutation engine."""
from domain import FIELDS, make_entry, update_entry
from lexer import parse_int, parse_limit, parse_rollback, normalize
from search import filter_entries, leaderboard


class OperationEngine:
    """Executes validated mutations, queries and rollback requests."""

    def __init__(self, repository, journal):
        """Wire the repository and its journal together."""
        self.repo = repository
        self.journal = journal

    def handle(self, command, tokens):
        """Dispatch one command after main has normalized its name."""
        if command == "REGISTER":
            return self._register(tokens)
        if command == "UPDATE":
            return self._update(tokens)
        if command == "REMOVE":
            return self._remove(tokens)
        if command == "ROLLBACK":
            return self._rollback(tokens)
        if command == "FILTER":
            return self._filter(tokens)
        if command == "LEADERBOARD":
            return self._leaderboard(tokens)
        if command == "REPORT":
            return self._report(tokens)
        return False, ["ERR UNKNOWN_CMD"]

    def _register(self, tokens):
        if len(tokens) != 6:
            return False, ["ERR SYNTAX"]
        port = parse_int(tokens[1], 0, 65535)
        risk = parse_int(tokens[5], 0, 1000)
        entry = make_entry(tokens[0], port, tokens[2], tokens[3], tokens[4], risk)
        if entry is None:
            return False, ["ERR BAD_ARG"]
        if self.repo.contains(entry.ident):
            return False, ["ERR DUPLICATE"]
        before = self.repo.snapshot()
        self.repo.add(entry)
        self.journal.record_state("REGISTER", before)
        return True, ["OK REGISTER id=" + entry.ident]

    def _update(self, tokens):
        if len(tokens) != 3:
            return False, ["ERR SYNTAX"]
        entry = self.repo.get(tokens[0])
        if entry is None or not entry.active:
            return False, ["ERR NOT_FOUND"]
        field = normalize(tokens[1])
        before = self.repo.snapshot()
        if field not in FIELDS or not update_entry(entry, field, tokens[2]):
            return False, ["ERR BAD_ARG"]
        self.journal.record_state("UPDATE", before)
        value = getattr(entry, field.lower())
        return True, ["OK UPDATE id=%s %s=%s" % (entry.ident, field, value)]

    def _remove(self, tokens):
        if len(tokens) != 1:
            return False, ["ERR SYNTAX"]
        before = self.repo.snapshot()
        if not self.repo.remove(tokens[0]):
            return False, ["ERR NOT_FOUND"]
        self.journal.record_state("REMOVE", before)
        return True, ["OK REMOVE id=" + tokens[0]]

    def _rollback(self, tokens):
        steps = parse_rollback(tokens)
        if steps is None:
            return False, ["ERR BAD_ARG"]
        applied = self.journal.rollback(self.repo, steps)
        if applied is None:
            return False, ["ERR EMPTY"]
        return True, ["OK ROLLBACK applied=%d" % applied]

    def _filter(self, tokens):
        if len(tokens) != 3:
            return False, ["ERR SYNTAX"]
        rows = filter_entries(self.repo.all(), tokens[0], tokens[1], tokens[2])
        if rows is None:
            return False, ["ERR BAD_ARG"]
        lines = [line for entry in rows for line in (format_entry(entry),)]
        lines.append("FILTER count=%d" % len(rows))
        return True, lines

    def _leaderboard(self, tokens):
        limit = parse_limit(tokens)
        if limit is False:
            return False, ["ERR BAD_ARG"]
        rows = leaderboard(self.repo.active(), 5 if limit is None else limit)
        lines = ["RANK rank=%d id=%s risk=%d" % (i + 1, entry.ident, entry.risk)
                 for i, entry in enumerate(rows)]
        lines.append("LEADERBOARD count=%d" % len(rows))
        return True, lines

    def _report(self, tokens):
        if tokens:
            return False, ["ERR SYNTAX"]
        from metrics import build_report
        return True, [build_report(self.repo.active())]


def format_entry(entry):
    """Render one canonical record line used by FILTER."""
    state = "active" if entry.active else "removed"
    return "ENTRY id=%s port=%d proto=%s peer=%s tier=%s risk=%d status=%s" % (
        entry.ident, entry.port, entry.proto, entry.peer, entry.tier, entry.risk, state)
