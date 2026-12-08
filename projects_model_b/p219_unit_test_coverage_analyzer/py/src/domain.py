"""Coverage domain entities, invariant checks and status policy."""

from dataclasses import dataclass

from lexer import is_ident, validate_path

MAX_LINES = 10_000_000
STATUS_PASS = "PASS"
STATUS_WARN = "WARN"
STATUS_GAP = "GAP"
STATUS_VALUES = (STATUS_PASS, STATUS_WARN, STATUS_GAP)


class DomainError(ValueError):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class CoverageUnit:
    """Immutable snapshot of one coverage record."""

    uid: str
    path: str
    total: int
    covered: int
    threshold: int
    bps: int
    status: str


def coverage_bps(total, covered):
    """Return non-negative floor coverage in basis points."""
    return (covered * 10000) // total


def status_for(bps, threshold):
    """Classify coverage against the configured target band."""
    if bps >= threshold:
        return STATUS_PASS
    if bps >= threshold - 1000:
        return STATUS_WARN
    return STATUS_GAP


def build_unit(uid, path, total, covered, threshold):
    """Validate invariants and construct a normalized unit."""
    if not is_ident(uid):
        raise DomainError("BAD_ID")
    try:
        validate_path(path)
    except ValueError:
        raise DomainError("SYNTAX")
    if total < 1 or total > MAX_LINES:
        raise DomainError("RANGE")
    if covered < 0 or covered > total:
        raise DomainError("RANGE")
    if threshold < 0 or threshold > 10000:
        raise DomainError("RANGE")
    bps = coverage_bps(total, covered)
    return CoverageUnit(uid, path, total, covered, threshold, bps, status_for(bps, threshold))


def unit_line(unit):
    """Render the canonical single-unit protocol line."""
    return (
        f"UNIT id={unit.uid} path={unit.path} total={unit.total} "
        f"covered={unit.covered} bps={unit.bps} threshold={unit.threshold} "
        f"status={unit.status}"
    )
