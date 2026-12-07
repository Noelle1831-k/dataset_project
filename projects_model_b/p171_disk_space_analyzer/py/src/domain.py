"""Disk-entry domain types, invariants, and alert policy."""
from dataclasses import dataclass

KINDS = ("FILE", "DIR")
MAX_SIZE = 10 ** 15
ALERT_BYTES = 1_000_000


@dataclass
class DiskEntry:
    path: str
    size: int
    kind: str


def build_entry(path: str, size: int, kind: str):
    """Build a valid entry or return None for a broken invariant."""
    if not path or size is None or size < 0 or size > MAX_SIZE:
        return None
    if kind not in KINDS:
        return None
    return DiskEntry(path, size, kind)


def should_alert(entry: DiskEntry) -> bool:
    """Apply the deterministic large-entry policy."""
    return entry.size >= ALERT_BYTES


def size_in_bounds(size) -> bool:
    """Check the shared numeric domain before mutation."""
    return size is not None and 0 <= size <= MAX_SIZE
