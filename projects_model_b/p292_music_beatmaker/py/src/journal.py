"""Snapshot history and deterministic rollback replay."""

import copy

from domain import Config
from lexer import InputError
from registry import Repository


class JournalLog:
    """A bounded-by-input history of post-mutation snapshots."""

    def __init__(self):
        self.entries = []
        self.base = None

    def start(self, repo, config):
        """Record the empty pre-history state as the rollback floor."""
        self.base = (copy.deepcopy(repo), copy.deepcopy(config))

    def record(self, repo, config, label):
        """Append a deep copy after one successful mutation."""
        self.entries.append((copy.deepcopy(repo), copy.deepcopy(config), label))

    def depth(self):
        return len(self.entries)

    def rollback(self, count):
        """Restore the state before the last count mutations."""
        if count < 0:
            raise InputError("RANGE", "negative rollback")
        if count > len(self.entries):
            raise InputError("RANGE", "rollback exceeds history")
        if count == 0:
            return None
        if count == len(self.entries):
            repo, config = self.base
            self.entries.clear()
        else:
            keep = len(self.entries) - count - 1
            repo, config, _label = self.entries[keep]
            self.entries = self.entries[:keep + 1]
        return copy.deepcopy(repo), copy.deepcopy(config)

    def labels(self):
        return [entry[2] for entry in self.entries]

    def latest(self):
        return self.entries[-1][2] if self.entries else "BASE"
