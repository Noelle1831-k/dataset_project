"""Indexed in-memory threat repository with revision tracking."""
from dataclasses import dataclass, field
from lexer import LexError
from domain import Threat


@dataclass
class Registry:
    """A map-backed repository whose mutations advance a monotonic revision."""
    records: dict = field(default_factory=dict)
    revision: int = 0

    def add(self, threat):
        """Insert a new threat, rejecting duplicate identifiers."""
        if threat.ident in self.records:
            raise LexError("DUPLICATE")
        self.records[threat.ident] = threat
        self.revision += 1

    def get(self, ident):
        """Look up a threat or raise a stable NOT_FOUND code."""
        threat = self.records.get(ident)
        if threat is None:
            raise LexError("NOT_FOUND")
        return threat

    def replace(self, threat):
        """Commit an already validated update."""
        if threat.ident not in self.records:
            raise LexError("NOT_FOUND")
        self.records[threat.ident] = threat
        self.revision += 1

    def remove(self, ident):
        """Delete an existing threat and return it."""
        threat = self.get(ident)
        del self.records[ident]
        self.revision += 1
        return threat

    def clone(self):
        """Create the deep-enough snapshot used by journal rollback."""
        return Registry(dict(self.records), self.revision)

    def ordered(self):
        """Return all threats by ascending canonical identifier."""
        return [self.records[key] for key in sorted(self.records)]

    def counts(self):
        """Aggregate lifecycle counters without mutating state."""
        total = len(self.records)
        open_count = sum(1 for t in self.records.values() if t.status == "OPEN")
        mitigated = sum(1 for t in self.records.values() if t.status == "MITIGATED")
        ignored = sum(1 for t in self.records.values() if t.status == "IGNORED")
        alerts = sum(1 for t in self.records.values() if t.alert)
        return total, open_count, mitigated, ignored, alerts

    def restore(self, snapshot):
        """Replace all state from a journal snapshot."""
        self.records = dict(snapshot.records)
        self.revision = snapshot.revision
