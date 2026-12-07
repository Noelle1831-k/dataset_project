"""Undo journal and reverse replay."""
from dataclasses import dataclass

from domain import DiskEntry


@dataclass
class Change:
    path: str
    existed: bool
    prior_size: int
    prior_kind: str


class JournalLog:
    """Transaction history storing compact before-images."""

    def __init__(self):
        self.changes = []

    def record(self, change: Change) -> None:
        self.changes.append(change)

    def replay(self, registry, steps: int) -> int:
        restored = 0
        while restored < steps and self.changes:
            change = self.changes.pop()
            if change.existed:
                registry.put(DiskEntry(change.path, change.prior_size, change.prior_kind))
            else:
                registry.discard(change.path)
            restored += 1
        return restored

    def depth(self) -> int:
        return len(self.changes)
