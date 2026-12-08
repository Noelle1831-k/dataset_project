"""Snapshot journal and transactional rollback replay."""
from dataclasses import dataclass
import copy

from lexer import CliError
from domain import MAX_SNAPSHOTS, ST_RANGE, ST_ARG


@dataclass
class Snapshot:
    """A detached state captured immediately before a mutation."""

    rows: list
    version: int
    operation: str


class JournalLog:
    """Per-dataset bounded history of pre-mutation snapshots."""

    def __init__(self):
        self._history = {}

    def record(self, dataset, operation):
        """Capture a dataset before a mutation, dropping the oldest overflow."""
        history = self._history.setdefault(dataset.ident, [])
        history.append(Snapshot(dataset.copy_rows(), dataset.version, operation))
        while len(history) > MAX_SNAPSHOTS:
            history.pop(0)

    def depth(self, ident):
        """Return how many rollback steps remain for a table."""
        return len(self._history.get(ident, []))

    def rollback(self, dataset, steps):
        """Restore the state preceding the requested number of mutations."""
        history = self._history.get(dataset.ident, [])
        if steps < 0 or steps > MAX_SNAPSHOTS:
            raise CliError("ARG")
        if steps > len(history):
            raise CliError(ST_RANGE)
        if steps == 0:
            return dataset.version
        target = len(history) - steps
        snapshot = history[target]
        dataset.rows = copy.deepcopy(snapshot.rows)
        dataset.version = snapshot.version
        del history[target:]
        return dataset.version
