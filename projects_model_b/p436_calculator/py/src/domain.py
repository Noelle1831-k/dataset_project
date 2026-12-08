"""Domain entities, calculation policies and invariant guards."""
from __future__ import annotations

KINDS = ("RAW", "SCI", "CONV", "PCT")
STATUS_ACTIVE = "ACTIVE"
STATUS_ARCHIVED = "ARCHIVED"
STATUSES = (STATUS_ACTIVE, STATUS_ARCHIVED)
FIELDS = ("name", "kind", "status", "value")
UNIT_FACTORS = {"M": 1000000, "CM": 10000, "MM": 1000,
                "KM": 1000000000, "IN": 25400, "FT": 304800}
VALUE_LIMIT = 10 ** 15
BP_LIMIT = 10000
PCT_BASE = 1000000
MANTISSA_LIMIT = 10 ** 9
EXP_LIMIT = 9


class Record:
    """One named calculator slot with exact integer micro-unit value."""

    __slots__ = ("rid", "name", "kind", "value", "status", "ops", "rev")

    def __init__(self, rid, name, kind, value):
        self.rid = rid
        self.name = name
        self.kind = kind
        self.value = value
        self.status = STATUS_ACTIVE
        self.ops = 0
        self.rev = 1


def trunc_div(num, den):
    """Integer division truncated toward zero with an explicit sign."""
    if den == 0:
        return 0
    magnitude = abs(num) // abs(den)
    if (num < 0) != (den < 0):
        return -magnitude
    return magnitude


def calc_sci(mantissa, exponent):
    """Apply mantissa * 10^exp exactly, truncating toward zero for exp < 0."""
    if abs(mantissa) > MANTISSA_LIMIT:
        return None
    if exponent < -EXP_LIMIT or exponent > EXP_LIMIT:
        return None
    if exponent >= 0:
        value = mantissa * (10 ** exponent)
    else:
        value = trunc_div(mantissa, 10 ** (-exponent))
    if value > VALUE_LIMIT or value < -VALUE_LIMIT:
        return None
    return value


def calc_pct(basis_points):
    """Convert basis points of the 1,000,000 mu base into micro-units."""
    if basis_points < 0 or basis_points > BP_LIMIT:
        return None
    return (PCT_BASE * basis_points) // BP_LIMIT


def calc_unit(amount, unit):
    """Convert a whole-unit amount into micro-units using integer factors."""
    factor = UNIT_FACTORS.get(unit)
    if factor is None:
        return None
    value = amount * factor
    if value > VALUE_LIMIT or value < -VALUE_LIMIT:
        return None
    return value


def snapshot(record):
    """Freeze a record into a replayable image tuple."""
    return (record.rid, record.name, record.kind, record.value,
            record.status, record.ops, record.rev)


def restore(image):
    """Rebuild a record from a frozen image tuple."""
    record = Record(image[0], image[1], image[2], image[3])
    record.status = image[4]
    record.ops = image[5]
    record.rev = image[6]
    return record


def touch(record):
    """Stamp an accepted mutation onto a record."""
    record.ops += 1
    record.rev += 1


def classify(record):
    """Human-facing label combining status with record kind."""
    if record is None:
        return "MISSING"
    return record.status + ":" + record.kind
