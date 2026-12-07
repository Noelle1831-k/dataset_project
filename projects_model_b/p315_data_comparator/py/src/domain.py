"""Comparator entities, constants and small invariant helpers."""
from dataclasses import dataclass, field

MIN_CELL = -1000000000
MAX_CELL = 1000000000
MIN_COLS = 1
MAX_COLS = 8
MAX_ROWS = 10000


@dataclass
class Dataset:
    """An ordered-width matrix keyed by stable row identifiers."""
    ident: str
    ncols: int
    rows: dict = field(default_factory=dict)

    def row_count(self):
        return len(self.rows)

    def fits(self, values):
        return len(values) == self.ncols


def make_dataset(ident, ncols):
    """Construct a validated dataset shell."""
    return Dataset(ident, ncols, {})


def cell_in_range(value):
    return MIN_CELL <= value <= MAX_CELL


def row_matches(dataset, row_id, wanted):
    """Small predicate used by registry and operation lookups."""
    return row_id in dataset.rows and dataset.rows[row_id] == wanted


def encode_row(values):
    """Render cells as the canonical comma payload."""
    return ",".join(str(value) for value in values)


def ordered_ids(dataset):
    """Return the deterministic ASCII row-id order."""
    return sorted(dataset.rows.keys())
