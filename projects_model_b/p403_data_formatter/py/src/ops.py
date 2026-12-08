"""Stateful formatter operations and their policy rules."""
from lexer import CliError, require_keys, decode_int, decode_list, decode_row
from domain import Dataset, MAX_SNAPSHOTS, ST_ARG
from registry import Registry
from journal import JournalLog
from search import filter_rows, dedupe_rows, sort_rows, reverse_rows, rank_tables
from metrics import render_report


class OperationEngine:
    """Coordinates repository access, validation, snapshots, and mutations."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def _column_index(self, dataset, text):
        index = decode_int(text)
        if index < 0 or index >= dataset.width():
            raise CliError(ST_ARG)
        return index

    def define(self, params):
        """Register a fresh empty table schema."""
        require_keys(params, ("id", "name", "cols"))
        columns = decode_list(params["cols"], 8)
        dataset = Dataset.build(params["id"], params["name"], columns)
        self.registry.add(dataset)
        return ["OK DEFINE {} cols={}".format(dataset.ident, dataset.width())]

    def append(self, params):
        """Append a validated row while preserving the old state."""
        require_keys(params, ("id", "vals"))
        dataset = self.registry.get(params["id"])
        values = decode_row(params["vals"], dataset.width())
        self.journal.record(dataset, "APPEND")
        dataset.add_row(values)
        return ["OK APPEND {} rows={}".format(dataset.ident, len(dataset.rows))]

    def filter(self, params):
        """Retain rows whose selected cell lies in an inclusive range."""
        require_keys(params, ("id", "col", "min", "max"))
        dataset = self.registry.get(params["id"])
        index = self._column_index(dataset, params["col"])
        low, high = decode_int(params["min"]), decode_int(params["max"])
        if low > high:
            raise CliError(ST_ARG)
        kept = filter_rows(dataset.rows, index, low, high)
        self.journal.record(dataset, "FILTER")
        dataset.replace_rows(kept)
        return ["OK FILTER {} kept={}".format(dataset.ident, len(kept))]

    def format(self, params):
        """Apply sorting, first-occurrence deduplication, or reversal."""
        require_keys(params, ("id", "action"), ("col",))
        dataset = self.registry.get(params["id"])
        action = params["action"]
        if action == "sort":
            if "col" not in params:
                raise CliError(ST_ARG)
            rows = sort_rows(dataset.rows, self._column_index(dataset, params["col"]))
        elif action == "dedupe":
            if "col" in params:
                raise CliError(ST_ARG)
            rows = dedupe_rows(dataset.rows)
        elif action == "reverse":
            if "col" in params:
                raise CliError(ST_ARG)
            rows = reverse_rows(dataset.rows)
        else:
            raise CliError(ST_ARG)
        self.journal.record(dataset, "FORMAT")
        dataset.replace_rows(rows)
        return ["OK FORMAT {} {} rows={}".format(dataset.ident, action, len(rows))]

    def rollback(self, params):
        """Rewind the mutation journal by a whole number of steps."""
        require_keys(params, ("id", "steps"))
        dataset = self.registry.get(params["id"])
        steps = decode_int(params["steps"])
        if steps < 0 or steps > MAX_SNAPSHOTS:
            raise CliError(ST_ARG)
        version = self.journal.rollback(dataset, steps)
        return ["OK ROLLBACK {} version={}".format(dataset.ident, version)]

    def report(self, params):
        """Render row, duplicate, and per-column integer statistics."""
        require_keys(params, ("id",))
        return render_report(self.registry.get(params["id"]))

    def leaderboard(self, params):
        """Rank tables by aggregate metric with deterministic id ties."""
        require_keys(params, ("metric", "top"))
        metric = params["metric"]
        if metric not in ("sum", "rows", "unique"):
            raise CliError(ST_ARG)
        top = decode_int(params["top"])
        if top < 1 or top > 20:
            raise CliError(ST_ARG)
        rows = rank_tables(self.registry.values(), metric, top)
        lines = ["LEADERBOARD metric={} count={}".format(metric, len(rows))]
        for position, (ident, value) in enumerate(rows, 1):
            lines.append("RANK pos={} id={} value={}".format(position, ident, value))
        return lines
