"""Predicate scans, multi-key sorting, and top-K correlation rankings."""

from domain import is_eligible_pair
from metrics import MetricsError, correlate_basis


class SearchError(Exception):
    """A query-level error that does not mutate the repository."""

    def __init__(self, code, detail):
        super().__init__(detail)
        self.code = code


def eligible_candidates(repository, anchor, group=None):
    """Scan the repository for non-anchor series with three paired samples."""
    result = []
    for item in repository.all_series():
        if item.ident == anchor.ident:
            continue
        if group is not None and item.group != group:
            continue
        if not is_eligible_pair(anchor, item):
            continue
        result.append(item)
    return result


def compare_rows(left, right):
    """Absolute coefficient descending, signed coefficient descending, id."""
    left_key = (-abs(left["coeff"]), -left["coeff"], left["ident"])
    right_key = (-abs(right["coeff"]), -right["coeff"], right["ident"])
    return -1 if left_key < right_key else (1 if left_key > right_key else 0)


def rank_candidates(repository, anchor, method, limit, group=None):
    """Compute and sort candidates, skipping vectors with zero variance."""
    rows = []
    for item in eligible_candidates(repository, anchor, group):
        try:
            coeff = correlate_basis(anchor.samples, item.samples, method)
        except MetricsError:
            continue
        rows.append({"ident": item.ident, "coeff": coeff})
    rows.sort(key=lambda row: (-abs(row["coeff"]), -row["coeff"], row["ident"]))
    if not rows:
        raise SearchError("EMPTY", "no rankable candidates")
    return rows[:limit]


def select_prefix(left, right):
    """Return the paired observation prefixes used by correlation."""
    size = min(len(left), len(right))
    return left[:size], right[:size]


def filter_by_group(repository, group):
    """Predicate helper used by diagnostics and rank scans."""
    return [item for item in repository.all_series() if item.group == group]


def eligible_count(repository, anchor):
    """Count candidates without running coefficient arithmetic."""
    return len(eligible_candidates(repository, anchor))
