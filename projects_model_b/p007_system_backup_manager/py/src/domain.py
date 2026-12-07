"""Backup archive entity, mode constants and invariant enforcement."""

from dataclasses import dataclass

from lexer import LexError, VALID_MODES, valid_id, valid_target

MODE_FULL = "FULL"
MODE_INCR = "INCR"
DEFAULT_RATIO = {MODE_FULL: 9000, MODE_INCR: 3000}
SIZE_MAX = 1000000
RATIO_MAX = 10000


@dataclass
class Archive:
    """One restorable backup archive held by the registry."""

    ident: str
    target: str
    mode: str
    size: int
    ratio: int

    def effective(self):
        """Compressed footprint in whole MB (floor division)."""
        return (self.size * self.ratio) // 10000

    def clone(self):
        """Value copy used by journal snapshots."""
        return Archive(self.ident, self.target, self.mode, self.size, self.ratio)


def check_mode(value):
    """Normalise and validate a backup mode token."""
    mode = value.upper()
    if mode not in VALID_MODES:
        raise LexError("BAD_MODE")
    return mode


def default_ratio(mode):
    """Policy default compression ratio for a freshly registered archive."""
    return DEFAULT_RATIO[mode]


def build_archive(ident, target, mode, size, ratio=None):
    """Validate every invariant and construct an Archive."""
    if not valid_id(ident):
        raise LexError("BAD_ID")
    if not valid_target(target):
        raise LexError("BAD_TARGET")
    mode = check_mode(mode)
    if size < 0 or size > SIZE_MAX:
        raise LexError("RANGE")
    if ratio is None:
        ratio = default_ratio(mode)
    if ratio < 0 or ratio > RATIO_MAX:
        raise LexError("RANGE")
    return Archive(ident, target, mode, size, ratio)


def restore_cost(archive):
    """Deterministic restore effort in integer cost points."""
    return (archive.effective() * 3) // 2 + 7


def restore_status(cost, budget):
    """Classify a restore plan against an optional budget."""
    if budget is None or budget >= cost:
        return "FULL", 0
    if budget <= 0:
        return "BLOCKED", cost
    return "PARTIAL", cost - budget
