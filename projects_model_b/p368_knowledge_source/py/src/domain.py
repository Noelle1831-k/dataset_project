"""Knowledge-source entities, invariants, and interval arithmetic."""

import re

MIN_PAGES = 1
MAX_PAGES = 100000
MAX_QUALITY = 1000
TEXT_RE = re.compile(r"^[A-Za-z0-9_-]{1,32}$")
FIELDS = ("title", "category", "pages", "quality")


class DomainError(Exception):
    """A domain-invariant failure carrying a protocol error code."""

    def __init__(self, code="DOMAIN"):
        super().__init__(code)
        self.code = code


class Source:
    """Mutable library record with non-overlapping highlight spans."""

    def __init__(self, ident, title, category, pages, quality, spans=None):
        self.ident = ident
        self.title = title
        self.category = category
        self.pages = pages
        self.quality = quality
        self.spans = [list(pair) for pair in spans or []]

    def copy(self):
        return Source(self.ident, self.title, self.category, self.pages, self.quality, self.spans)


def check_text(value, label):
    if not TEXT_RE.match(value):
        raise DomainError("ARG")
    if label == "category" and len(value) > 16:
        raise DomainError("ARG")
    return value


def make_source(ident, title, category, pages, quality):
    """Build a record after applying all field invariants."""
    check_text(title, "title")
    check_text(category, "category")
    if not MIN_PAGES <= pages <= MAX_PAGES or not 0 <= quality <= MAX_QUALITY:
        raise DomainError("DOMAIN")
    return Source(ident, title, category, pages, quality, [])


def apply_update(source, field, raw_value, decode_int):
    """Validate and apply one updatable field, preserving coverage bounds."""
    if field not in FIELDS:
        raise DomainError("ARG")
    if field in ("title", "category"):
        value = check_text(raw_value, field)
        setattr(source, field, value)
        return
    low = MIN_PAGES if field == "pages" else 0
    high = MAX_PAGES if field == "pages" else MAX_QUALITY
    value = decode_int(raw_value, low, high)
    if field == "pages" and source.spans and max(pair[1] for pair in source.spans) > value:
        raise DomainError("DOMAIN")
    setattr(source, field, value)


def merge_span(spans, start, end):
    """Insert a half-open interval and merge every overlap."""
    if start < 0 or end > MAX_PAGES or start >= end:
        raise DomainError("DOMAIN")
    merged = []
    lo, hi = start, end
    for old_lo, old_hi in sorted(spans):
        if old_hi < lo or old_lo > hi:
            merged.append([old_lo, old_hi])
        else:
            lo = min(lo, old_lo)
            hi = max(hi, old_hi)
    merged.append([lo, hi])
    return sorted(merged)


def covered_units(spans):
    return sum(end - start for start, end in spans)


def coverage_bp(spans, pages):
    if pages <= 0:
        return 0
    return covered_units(spans) * 10000 // pages
