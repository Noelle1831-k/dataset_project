"""DOMAIN: immutable file records, categories and invariant checks."""
from dataclasses import dataclass

CATEGORY_RE = None


@dataclass(frozen=True)
class FileRecord:
    """Represents one catalogued file."""
    id: int
    path: str
    size: int
    category: str


def category_valid(category):
    """Accept lowercase category identifiers only."""
    if not category or len(category) > 32:
        return False
    if not (category[0].islower() and category[0].isalpha()):
        return False
    return all(ch.islower() or ch.isdigit() or ch == "_" for ch in category)


def build_record(record_id, path, size, category):
    """Construct a record and enforce all domain invariants."""
    if record_id < 1 or record_id > 999999:
        raise ValueError("ARG")
    if size < 0 or size > 2147483647:
        raise ValueError("ARG")
    if not path or len(path) > 64 or any(ch.isspace() for ch in path):
        raise ValueError("ARG")
    if not category_valid(category):
        raise ValueError("ARG")
    return FileRecord(record_id, path, size, category)


def describe(record):
    """Canonical key=value representation used by every output formatter."""
    return "id={} path={} size={} category={}".format(
        record.id, record.path, record.size, record.category)


def record_key(record):
    """Stable sort key: larger size first, then smaller identifier."""
    return (-record.size, record.id)
