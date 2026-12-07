"""Indexed repository for match records and aggregate counters."""
from lexer import TokenError
from domain import STATUS_OPEN, STATUS_VOID, STATUS_SETTLED

MAX_MATCHES = 64


class Repository:
    """Small in-memory repository with a league index and status counters."""

    def __init__(self):
        self._items = {}
        self._league_index = {}
        self._status_counts = {STATUS_OPEN: 0, STATUS_VOID: 0, STATUS_SETTLED: 0}

    def __len__(self):
        return len(self._items)

    def contains(self, match_id):
        return match_id in self._items

    def get(self, match_id):
        """Look up one record or raise the protocol NOT_FOUND code."""
        if match_id not in self._items:
            raise TokenError("NOT_FOUND")
        return self._items[match_id]

    def add(self, match):
        """Insert a unique record while maintaining both secondary indexes."""
        if match.match_id in self._items:
            raise TokenError("DUPLICATE")
        if len(self._items) >= MAX_MATCHES:
            raise TokenError("LIMIT")
        self._items[match.match_id] = match
        self._league_index.setdefault(match.league, set()).add(match.match_id)
        self._status_counts[match.status] += 1

    def replace(self, match):
        """Replace an existing record after reindexing league and status."""
        old = self.get(match.match_id)
        self._league_index[old.league].discard(match.match_id)
        if not self._league_index[old.league]:
            del self._league_index[old.league]
        self._status_counts[old.status] -= 1
        self._items[match.match_id] = match
        self._league_index.setdefault(match.league, set()).add(match.match_id)
        self._status_counts[match.status] += 1
        return match

    def remove(self, match_id):
        """Delete a record and all of its index entries."""
        match = self.get(match_id)
        del self._items[match_id]
        self._league_index[match.league].discard(match_id)
        if not self._league_index[match.league]:
            del self._league_index[match.league]
        self._status_counts[match.status] -= 1
        return match

    def all(self):
        return [self._items[key] for key in sorted(self._items)]

    def by_league(self, league):
        return [self._items[key] for key in sorted(self._league_index.get(league, ()))]

    def counts(self):
        return dict(self._status_counts)

    def snapshot(self):
        """Capture all records, preserving repeatable journal rollback."""
        return [match.clone() for match in self.all()]

    def restore(self, snapshot):
        """Replace repository state with a previously captured snapshot."""
        self._items = {}
        self._league_index = {}
        self._status_counts = {STATUS_OPEN: 0, STATUS_VOID: 0, STATUS_SETTLED: 0}
        for match in snapshot:
            self.add(match.clone())
