"""Persistent inverse journal supporting deterministic multi-step rollback."""

from dataclasses import dataclass
from lexer import CliError
from domain import copy_track


@dataclass
class JournalEntry:
    """The state before one successful mutation."""

    kind: str
    track_id: str
    prior: object
    existed: bool
    prior_revision: int


class JournalLog:
    """Append-only history whose suffix can be replayed in reverse."""

    def __init__(self):
        self.entries = []

    def record(self, kind, prior, existed, revision, track_id=None):
        if track_id is None:
            track_id = prior.track_id if prior is not None else ""
        self.entries.append(JournalEntry(kind, track_id, copy_track(prior), existed, revision))

    def depth(self):
        return len(self.entries)

    def rollback(self, registry, steps):
        """Undo exactly `steps` entries, returning the restored revision."""
        if steps < 1 or steps > len(self.entries):
            raise CliError("RANGE", "steps=" + str(steps))
        restored_revision = registry.revision
        for _ in range(steps):
            entry = self.entries.pop()
            restored_revision = entry.prior_revision
            if not entry.existed:
                registry.drop(entry.track_id)
            else:
                registry.replace(entry.prior)
        registry.revision = restored_revision
        return restored_revision

    def last_kind(self):
        return self.entries[-1].kind if self.entries else ""
