"""Stateful comparator operations and their protocol-level policies."""
from domain import MAX_COLS, MIN_COLS
from journal import JournalLog
from lexer import DecodeError, decode_columns, parse_uint, valid_id
from registry import Registry


def error(code):
    return [f"ERR {code}"]


class OperationEngine:
    """Owns the registry and journal; each method returns output lines."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def _ids(self, tokens, positions):
        for position in positions:
            if not valid_id(tokens[position]):
                return False
        return True

    def register(self, tokens):
        if len(tokens) != 3:
            return error("ARGS")
        if not self._ids(tokens, (1,)):
            return error("ID")
        try:
            ncols = parse_uint(tokens[2], MIN_COLS, MAX_COLS)
        except DecodeError as exc:
            return error(exc.code)
        if self.registry.contains(tokens[1]):
            return error("EXISTS")
        dataset = self.registry.add(tokens[1], ncols)
        return [f"OK REGISTER {dataset.ident} cols={dataset.ncols}"]

    def upsert(self, tokens):
        if len(tokens) != 4:
            return error("ARGS")
        if not self._ids(tokens, (1, 2)):
            return error("ID")
        dataset = self.registry.get(tokens[1])
        if dataset is None:
            return error("NO_DATASET")
        try:
            values = decode_columns(tokens[3], dataset.ncols)
        except DecodeError as exc:
            return error(exc.code)
        row_id = tokens[2]
        old = dataset.rows.get(row_id)
        if old is not None and old == values:
            outcome = "SAME"
        elif old is None:
            self.journal.record(dataset.ident, row_id, False, [])
            dataset.rows[row_id] = values
            outcome = "NEW"
        else:
            self.journal.record(dataset.ident, row_id, True, old)
            dataset.rows[row_id] = values
            outcome = "UPDATE"
        return [f"OK UPSERT {dataset.ident} {row_id} {outcome}"]

    def remove(self, tokens):
        if len(tokens) != 3:
            return error("ARGS")
        if not self._ids(tokens, (1, 2)):
            return error("ID")
        dataset = self.registry.get(tokens[1])
        if dataset is None:
            return error("NO_DATASET")
        row_id = tokens[2]
        if row_id not in dataset.rows:
            return error("NO_ROW")
        self.journal.record(dataset.ident, row_id, True, dataset.rows[row_id])
        dataset.rows.pop(row_id)
        return [f"OK REMOVE {dataset.ident} {row_id}"]

    def rollback(self, tokens):
        if len(tokens) != 3:
            return error("ARGS")
        if not self._ids(tokens, (1,)):
            return error("ID")
        dataset = self.registry.get(tokens[1])
        if dataset is None:
            return error("NO_DATASET")
        try:
            steps = parse_uint(tokens[2], 0, 10000)
        except DecodeError as exc:
            return error(exc.code)
        if steps > 0 and self.journal.count(dataset.ident) == 0:
            return error("EMPTY")
        applied = self.journal.undo(dataset, steps)
        return [f"OK ROLLBACK {dataset.ident} {applied}"]
