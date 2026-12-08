"""SecurityWatcher entity definitions and domain invariants."""

from dataclasses import dataclass

KINDS = ("process", "file", "log")
STATUSES = ("active", "quarantined", "removed")
HIGH_RISK = 75
MAX_ID = 20
MAX_NAME = 28


@dataclass
class Entity:
    """A monitored process, file, or log source."""

    ident: str
    name: str
    kind: str
    risk: int
    status: str
    seq: int


def valid_token(text, limit):
    """Accept short, shell-safe artifact identifiers and display names."""
    if not text or len(text) > limit:
        return False
    for char in text:
        if not (char.isalnum() or char in "_-"):
            return False
    return True


def make_entity(ident, name, kind, risk, seq):
    """Build a validated active entity or return a domain error code."""
    if not valid_token(ident, MAX_ID):
        return None, "BAD_ID"
    if not valid_token(name, MAX_NAME):
        return None, "BAD_NAME"
    if kind not in KINDS:
        return None, "BAD_KIND"
    if risk < 0 or risk > 100:
        return None, "BAD_RISK"
    return Entity(ident, name, kind, risk, "active", seq), None


def clone_entity(entity):
    """Copy an entity so journal snapshots are immutable."""
    if entity is None:
        return None
    return Entity(entity.ident, entity.name, entity.kind,
                  entity.risk, entity.status, entity.seq)


def is_alert(entity):
    """An alert is an active artifact at or above the high-risk threshold."""
    return entity.status == "active" and entity.risk >= HIGH_RISK
