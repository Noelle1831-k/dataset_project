"""Coverage entities, heat bands, and invariant-preserving builders."""
from dataclasses import dataclass

BPS_SCALE = 10000
CRITICAL_BELOW = 5000
LOW_BELOW = 7000
MODERATE_BELOW = 8500
MAX_TOTAL = 1_000_000
HEAT_CRITICAL = "CRITICAL"
HEAT_LOW = "LOW"
HEAT_MODERATE = "MODERATE"
HEAT_HIGH = "HIGH"


@dataclass(frozen=True)
class FileRecord:
    """Immutable coverage snapshot for one source file."""

    file_id: str
    path: str
    total: int
    covered: int
    bps: int
    heat: str


def coverage_bps(covered, total):
    """Return non-negative floor coverage in basis points."""
    if total <= 0:
        return 0
    return covered * BPS_SCALE // total


def heat_for(bps):
    """Map a basis-point value onto the four heat bands."""
    if bps < CRITICAL_BELOW:
        return HEAT_CRITICAL
    if bps < LOW_BELOW:
        return HEAT_LOW
    if bps < MODERATE_BELOW:
        return HEAT_MODERATE
    return HEAT_HIGH


def build_record(file_id, path, total, covered):
    """Build a valid record or return None when an invariant is broken."""
    if not file_id or not path or total < 1 or total > MAX_TOTAL:
        return None
    if covered < 0 or covered > total:
        return None
    bps = coverage_bps(covered, total)
    return FileRecord(file_id, path, total, covered, bps, heat_for(bps))


def replace_measurements(record, total, covered):
    """Rebuild an existing record with new line measurements."""
    if record is None or total < 1 or total > MAX_TOTAL or covered < 0 or covered > total:
        return None
    return build_record(record.file_id, record.path, total, covered)


def is_valid_record(record):
    """Check the core numeric and naming invariants."""
    if record is None or not record.file_id or not record.path:
        return False
    if record.total < 1 or record.covered < 0 or record.covered > record.total:
        return False
    expected = coverage_bps(record.covered, record.total)
    return record.bps == expected and record.heat == heat_for(expected)
