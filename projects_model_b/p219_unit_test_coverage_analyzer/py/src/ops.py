"""Stateful command operations and policy orchestration."""

from domain import DomainError, build_unit, unit_line
from lexer import decode_int, decode_nonnegative, decode_positive, is_ident, parse_key_value, split_tokens
from registry import Registry
from journal import JournalLog
from search import filter_units, top_k
from metrics import build_report


class OperationEngine:
    """Routes parsed commands to repository, journal and analysis services."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def execute(self, tokens):
        if not tokens:
            return [], False
        command = tokens[0].upper()
        if command in ("EXIT", "QUIT"):
            self._arity(tokens, 1)
            return [], True
        handler = getattr(self, "_cmd_" + command.lower(), None)
        if handler is None:
            raise DomainError("UNKNOWN_COMMAND")
        return handler(tokens), False

    def _arity(self, tokens, expected):
        if len(tokens) != expected:
            raise DomainError("SYNTAX")

    def _cmd_register(self, tokens):
        self._arity(tokens, 6)
        total = decode_positive(tokens[3])
        covered = decode_nonnegative(tokens[4])
        threshold = decode_nonnegative(tokens[5])
        unit = build_unit(tokens[1], tokens[2], total, covered, threshold)
        if self.registry.contains(unit.uid):
            raise DomainError("DUP_ID")
        self.journal.record(self.registry)
        self.registry.add(unit)
        return [f"OK REGISTERED {unit.uid} {unit.bps}"]

    def _cmd_update(self, tokens):
        if len(tokens) not in (4, 5):
            raise DomainError("SYNTAX")
        old = self.registry.get(tokens[1])
        total = decode_positive(tokens[2])
        covered = decode_nonnegative(tokens[3])
        threshold = old.threshold if len(tokens) == 4 else decode_nonnegative(tokens[4])
        unit = build_unit(tokens[1], old.path, total, covered, threshold)
        self.journal.record(self.registry)
        self.registry.replace(unit)
        return [f"OK UPDATED {unit.uid} {unit.bps}"]

    def _cmd_remove(self, tokens):
        self._arity(tokens, 2)
        if not is_ident(tokens[1]):
            raise DomainError("BAD_ID")
        unit = self.registry.get(tokens[1])
        self.journal.record(self.registry)
        self.registry.remove(tokens[1])
        return [f"OK REMOVED {unit.uid}"]

    def _cmd_inspect(self, tokens):
        self._arity(tokens, 2)
        unit = self.registry.get(tokens[1])
        return [unit_line(unit)]

    def _cmd_filter(self, tokens):
        low, high, wanted = 0, 10000, None
        for token in tokens[1:]:
            key, raw = parse_key_value(token)
            if key == "min":
                low = decode_nonnegative(raw)
            elif key == "max":
                high = decode_nonnegative(raw)
            elif key == "status":
                wanted = raw.upper()
            else:
                raise DomainError("SYNTAX")
        if low > high:
            raise DomainError("RANGE")
        if wanted is not None and wanted not in ("PASS", "WARN", "GAP"):
            raise DomainError("BAD_STATUS")
        result = filter_units(self.registry.units(), low, high, wanted)
        return [unit_line(unit) for unit in result] if result else ["EMPTY"]

    def _cmd_leaderboard(self, tokens):
        if len(tokens) > 2:
            raise DomainError("SYNTAX")
        count = 5 if len(tokens) == 1 else decode_positive(tokens[1])
        rows = top_k(self.registry.units(), count)
        if not rows:
            return ["EMPTY"]
        return [f"RANK {rank} {unit.uid} {unit.bps}" for rank, unit in enumerate(rows, 1)]

    def _cmd_report(self, tokens):
        self._arity(tokens, 1)
        return build_report(self.registry.units())

    def _cmd_rollback(self, tokens):
        self._arity(tokens, 2)
        steps = decode_nonnegative(tokens[1])
        if steps < 1:
            raise DomainError("RANGE")
        if not self.journal.depth():
            raise DomainError("NO_HISTORY")
        remaining = self.journal.rollback(self.registry, steps)
        return [f"OK ROLLBACK {steps} {remaining}"]

    # Keep tokenization visible at the boundary for direct adapter tests.
    def tokenize(self, line):
        return split_tokens(line)
