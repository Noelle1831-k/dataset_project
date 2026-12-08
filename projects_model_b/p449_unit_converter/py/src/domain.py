"""Domain entities and invariant checks for conversion rules."""
from dataclasses import dataclass

SCALE = 1_000_000
ACTIVE = "ACTIVE"
DEFAULT_K = 3
MAX_JOURNAL = 256


class DomainError(Exception):
    """A validated command that violates a domain invariant."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Record:
    """A linear conversion rule and its deterministic use counter."""

    ident: str
    category: str
    source: str
    target: str
    factor: int
    offset: int
    uses: int = 0

    def copy(self):
        """Return a detached value copy suitable for a journal snapshot."""
        return Record(self.ident, self.category, self.source, self.target,
                      self.factor, self.offset, self.uses)


def make_record(pairs, names):
    """Build a fresh rule from already-decoded command values."""
    factor = pairs["factor"]
    if factor < 1 or factor > 1_000_000_000:
        raise DomainError("BAD_INT")
    return Record(names["id"], names["category"], names["from"], names["to"],
                  factor, pairs["offset"])


def update_record(record, factor, offset):
    """Validate and apply an update while preserving the usage counter."""
    if factor is None and offset is None:
        raise DomainError("BAD_SYNTAX")
    if factor is not None:
        if factor < 1 or factor > 1_000_000_000:
            raise DomainError("BAD_INT")
        record.factor = factor
    if offset is not None:
        record.offset = offset
    return record


def trunc_div(numerator, denominator):
    """Integer division truncated toward zero, independent of host language."""
    magnitude = abs(numerator) // denominator
    return -magnitude if numerator < 0 else magnitude


def convert_value(record, value):
    """Apply a linear rule using only exact scaled integer arithmetic."""
    return trunc_div(value * record.factor, SCALE) + record.offset
