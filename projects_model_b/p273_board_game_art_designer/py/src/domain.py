"""Domain assets, canonical labels, and invariant-preserving builders."""
from dataclasses import dataclass, replace

KINDS = ("BOARD", "CARD", "TOKEN", "TILE", "DIE")
STATUSES = ("DRAFT", "REVIEW", "APPROVED", "ARCHIVED")
TRANSITIONS = {
    "DRAFT": ("REVIEW",),
    "REVIEW": ("DRAFT", "APPROVED"),
    "APPROVED": ("ARCHIVED",),
    "ARCHIVED": (),
}


class DomainError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def bounded(value, low, high, label):
    """Validate an inclusive integer range."""
    if value is None or value < low or value > high:
        raise DomainError("BAD_ARG")
    return value


def canonical(value, choices, label):
    """Validate a domain label."""
    if value not in choices:
        raise DomainError("BAD_ARG")
    return value


@dataclass
class Asset:
    """One designed visual asset and its revision metadata."""

    id: str
    kind: str
    palette: int
    complexity: int
    score: int
    status: str
    rev: int


def build_asset(ident, fields):
    """Build a new asset from validated command fields."""
    kind = canonical(fields.get("kind"), KINDS, "kind")
    palette = bounded(fields.get("palette"), 0, 255, "palette")
    complexity = bounded(fields.get("complexity"), 1, 100, "complexity")
    score = bounded(fields.get("score"), 0, 1000, "score")
    status = fields.get("status", "DRAFT")
    canonical(status, STATUSES, "status")
    return Asset(ident, kind, palette, complexity, score, status, 1)


def snapshot(asset):
    """Copy an asset so journal entries cannot mutate with the registry."""
    return replace(asset)


def apply_update(asset, fields):
    """Return an updated copy after enforcing range and transition rules."""
    updated = replace(asset)
    if "kind" in fields:
        raise DomainError("BAD_ARG")
    if "palette" in fields:
        updated.palette = bounded(fields["palette"], 0, 255, "palette")
    if "complexity" in fields:
        updated.complexity = bounded(fields["complexity"], 1, 100, "complexity")
    if "score" in fields:
        updated.score = bounded(fields["score"], 0, 1000, "score")
    if "status" in fields:
        target = canonical(fields["status"], STATUSES, "status")
        if target != asset.status and target not in TRANSITIONS[asset.status]:
            raise DomainError("STATE")
        updated.status = target
    updated.rev = asset.rev + 1
    return updated


def alert_weight(asset):
    """Count policy alerts raised by one current asset snapshot."""
    total = 0
    if asset.score < 250:
        total += 1
    if asset.complexity >= 90:
        total += 1
    return total
