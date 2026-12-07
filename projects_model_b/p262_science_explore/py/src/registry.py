"""Indexed session repository with insertion order and aggregate counters."""
from domain import DOMAINS, Session


class Registry:
    """Dictionary-backed session store keyed by sid with a stable order list."""

    def __init__(self):
        self._items = {}
        self._order = []

    def add(self, session):
        """Insert a new session, rejecting duplicate identifiers."""
        if session.sid in self._items:
            return False
        self._items[session.sid] = session
        self._order.append(session.sid)
        return True

    def get(self, sid):
        return self._items.get(sid)

    def remove(self, sid):
        """Delete a session and keep the order list consistent."""
        if sid not in self._items:
            return False
        del self._items[sid]
        self._order = [key for key in self._order if key != sid]
        return True

    def sessions(self):
        """Iterate sessions in registration order."""
        rows = []
        for sid in self._order:
            session = self._items.get(sid)
            if session is not None:
                rows.append(session)
        return rows

    def session_count(self):
        return len(self._items)

    def total_trials(self):
        total = 0
        for session in self.sessions():
            total += len(session.trials)
        return total

    def counts_by_domain(self):
        counts = {}
        for domain in DOMAINS:
            counts[domain] = 0
        for session in self.sessions():
            if session.domain in counts:
                counts[session.domain] += 1
        return counts

    def total_outliers(self):
        total = 0
        for session in self.sessions():
            total += session.outliers()
        return total

    def snapshot(self):
        """Deep copy of the registry state for journal replay."""
        frozen = {}
        for session in self.sessions():
            frozen[session.sid] = session.clone()
        ordered = {}
        for sid in self._order:
            if sid in frozen:
                ordered[sid] = frozen[sid]
        return ordered

    def restore(self, frozen):
        """Replace the whole store with a previously frozen snapshot."""
        self._items = {}
        self._order = []
        for sid in frozen:
            session = frozen[sid].clone()
            self._items[sid] = session
            self._order.append(sid)


__all__ = ["Registry", "Session"]
