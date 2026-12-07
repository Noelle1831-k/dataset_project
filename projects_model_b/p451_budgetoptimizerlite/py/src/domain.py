"""Envelope entity, status constants and immutable snapshot helpers."""

MIN_LIMIT = 1
MAX_LIMIT = 100000000
NEAR_BPS = 9000
FULL_BPS = 10000
STATUS_OK = "OK"
STATUS_NEAR = "NEAR"
STATUS_OVER = "OVER"
MODES = ("ALL", "OK", "NEAR", "OVER")


class Envelope:
    """A budget envelope holding a hard limit and accumulated spending."""

    def __init__(self, ident, limit, spent=0):
        """Build an envelope from already validated integer fields."""
        self.ident = ident
        self.limit = limit
        self.spent = spent

    def util_bps(self):
        """Utilisation in floored basis points, never negative."""
        if self.limit <= 0:
            return 0
        return (self.spent * FULL_BPS) // self.limit

    def status(self):
        """Classify the envelope against the near and over thresholds."""
        if self.spent > self.limit:
            return STATUS_OVER
        if self.util_bps() >= NEAR_BPS:
            return STATUS_NEAR
        return STATUS_OK

    def remaining(self):
        """Signed headroom in cents, negative once overspent."""
        return self.limit - self.spent

    def matches(self, mode):
        """Test the envelope against a FILTER mode token."""
        if mode == "ALL":
            return True
        return self.status() == mode


class Snapshot:
    """Frozen pre-mutation state used by journal replay."""

    __slots__ = ("entries", "alerts")

    def __init__(self, entries, alerts):
        """Store a tuple of (id, limit, spent) rows plus the alert count."""
        self.entries = entries
        self.alerts = alerts


def snapshot_of(envelopes, alerts):
    """Freeze the current registry into a replayable snapshot."""
    rows = tuple((env.ident, env.limit, env.spent) for env in envelopes)
    return Snapshot(rows, alerts)


def restore_snapshot(snap):
    """Rebuild envelopes and the alert counter from a snapshot."""
    rebuilt = []
    for ident, limit, spent in snap.entries:
        rebuilt.append(Envelope(ident, limit, spent))
    return rebuilt, snap.alerts


def is_mode(tok):
    """Return True when tok names a supported filter mode."""
    return tok in MODES
