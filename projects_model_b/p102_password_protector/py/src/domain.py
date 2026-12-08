"""Vault record entities, composition invariants, and integer scoring."""

from dataclasses import dataclass

WEAK = "WEAK"
FAIR = "FAIR"
STRONG = "STRONG"
EXPIRED = "EXPIRED"
STATUSES = (WEAK, FAIR, STRONG, EXPIRED)
MAX_LENGTH = 255
MAX_AGE = 36500


class DomainError(Exception):
    """Invalid entity data with a protocol-safe error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Record:
    """One non-secret vault metadata row."""

    ident: str
    service: str
    upper: int
    lower: int
    digits: int
    symbols: int
    age: int
    score: int
    status: str
    version: int
    active: bool = True

    def clone(self):
        """Return an independent record copy for journal snapshots."""
        return Record(self.ident, self.service, self.upper, self.lower,
                      self.digits, self.symbols, self.age, self.score,
                      self.status, self.version, self.active)


def valid_label(text, limit):
    """Validate an ID or service label without punctuation surprises."""
    if not text or len(text) > limit:
        return False
    return all(ch.isalnum() or ch in "_-" for ch in text)


def strength_score(length, upper, lower, digits, symbols, age):
    """Compute the deterministic 0..10000 strength score."""
    classes = sum(1 for part in (upper, lower, digits, symbols) if part > 0)
    present = [part for part in (upper, lower, digits, symbols) if part > 0]
    variety = min(min(present), 10) if present else 0
    raw = 180 * min(length, 40) + 500 * classes + 120 * variety
    raw = min(10000, raw)
    penalty = max(0, age - 45) * 6
    return max(0, raw - penalty)


def derive_status(score, age):
    """Classify a record using exact threshold comparisons."""
    if age > 90:
        return EXPIRED
    if score < 3500:
        return WEAK
    if score < 7000:
        return FAIR
    return STRONG


def build_record(ident, service, upper, lower, digits, symbols, age, version=1):
    """Validate counts and construct a fully derived record."""
    if not valid_label(ident, 32):
        raise DomainError("ARG")
    if not valid_label(service, 24):
        raise DomainError("ARG")
    parts = (upper, lower, digits, symbols)
    if any(part < 0 or part > MAX_LENGTH for part in parts):
        raise DomainError("RANGE")
    length = sum(parts)
    if length < 1 or length > MAX_LENGTH:
        raise DomainError("RANGE")
    if age < 0 or age > MAX_AGE:
        raise DomainError("RANGE")
    score = strength_score(length, upper, lower, digits, symbols, age)
    status = derive_status(score, age)
    return Record(ident, service, upper, lower, digits, symbols, age,
                  score, status, version, True)


def policy_ok(record):
    """Return True when the record meets the baseline vault policy."""
    length = record.upper + record.lower + record.digits + record.symbols
    classes = sum(1 for part in (record.upper, record.lower, record.digits,
                                 record.symbols) if part > 0)
    return record.score >= 6000 and length >= 10 and classes >= 3 and record.age <= 90
