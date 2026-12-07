"""Stateful Sudoku policies, mutation rules and alert thresholds."""

from domain import build_cells, in_bounds, valid_symbol
from journal import JournalLog
from metrics import calculate_score, format_check, format_stats
from registry import Registry
from search import best_hint, total_candidates


class OperationError(Exception):
    """Domain rejection with a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class OperationEngine:
    """Coordinates registry operations, counters and undo history."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.difficulty = "EASY"
        self.moves = 0
        self.hints_count = 0
        self.undos = 0
        self._init_state("EASY")

    def _init_state(self, difficulty):
        self.difficulty = difficulty
        self.registry.load_cells(build_cells(difficulty))
        self.journal.clear()
        self.moves = 0
        self.hints_count = 0
        self.undos = 0

    def _counters(self):
        return {"moves": self.moves, "hints": self.hints_count, "undos": self.undos}

    def _restore_counters(self, counters):
        self.moves = counters["moves"]
        self.hints_count = counters["hints"]
        self.undos = counters["undos"]

    def init(self, args):
        difficulty = args.get("DIFFICULTY", "EASY")
        self._init_state(difficulty)
        filled = self.registry.filled()
        return f"OK INIT difficulty={difficulty.lower()} givens={filled} filled={filled}"

    def place(self, args):
        row, col, value = args["R"], args["C"], args["V"]
        if not in_bounds(row, col):
            raise OperationError("ERR_SCOPE")
        if not valid_symbol(value):
            raise OperationError("ERR_ARG")
        if self.registry.is_given(row, col):
            raise OperationError("ERR_FIXED")
        if self.registry.occupied(row, col):
            raise OperationError("ERR_OCCUPIED")
        if self.registry.would_conflict(row, col, value):
            raise OperationError("ERR_CONFLICT")
        self.journal.record(self.registry, self._counters())
        self.registry.assign(row, col, value)
        self.moves += 1
        return (f"OK PLACE r={row} c={col} v={value} "
                f"filled={self.registry.filled()} errors={self.registry.conflict_units()}")

    def remove(self, args):
        row, col = args["R"], args["C"]
        if not in_bounds(row, col):
            raise OperationError("ERR_SCOPE")
        if self.registry.is_given(row, col):
            raise OperationError("ERR_FIXED")
        if not self.registry.occupied(row, col):
            raise OperationError("ERR_EMPTY_CELL")
        self.journal.record(self.registry, self._counters())
        self.registry.clear(row, col)
        self.moves += 1
        return (f"OK REMOVE r={row} c={col} "
                f"filled={self.registry.filled()} errors={self.registry.conflict_units()}")

    def hint(self, args):
        choice = best_hint(self.registry)
        if choice is None:
            raise OperationError("ERR_NO_HINT")
        self.journal.record(self.registry, self._counters())
        self.hints_count += 1
        row, col, value, candidates = choice
        return f"OK HINT r={row} c={col} v={value} candidates={candidates}"

    def undo(self, args):
        amount = args.get("N", 1)
        if amount < 1:
            raise OperationError("ERR_ARG")
        restored = 0
        for _ in range(amount):
            snapshot = self.journal.pop()
            if snapshot is None:
                break
            self.registry.restore_grid(snapshot["grid"])
            self._restore_counters(snapshot["counters"])
            self.undos += 1
            restored += 1
        if restored == 0:
            raise OperationError("ERR_EMPTY")
        return f"OK UNDO n={restored} history={self.journal.size()} moves={self.moves}"

    def check(self, args):
        errors = self.registry.conflict_units()
        filled = self.registry.filled()
        status = "conflict" if errors else ("solved" if filled == 81 else "progress")
        candidates = total_candidates(self.registry)
        score = calculate_score(filled, self.difficulty, self.moves,
                                self.hints_count, self.undos, status == "solved")
        return format_check(status, filled, errors, candidates, score)

    def stats(self, args):
        errors = self.registry.conflict_units()
        filled = self.registry.filled()
        candidates = total_candidates(self.registry)
        solved = filled == 81 and errors == 0
        score = calculate_score(filled, self.difficulty, self.moves,
                                self.hints_count, self.undos, solved)
        return format_stats(self.difficulty, filled, errors, candidates,
                            self.moves, self.hints_count, self.undos, score, solved)
