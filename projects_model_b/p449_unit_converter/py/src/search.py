"""Predicate filtering and deterministic multi-key ranking."""
from registry import Repository


def filter_records(repository, category, source=None):
    """Return category/source matches sorted lexically by identifier."""
    records = [record for record in repository.records()
               if record.category == category
               and (source is None or record.source == source)]
    records.sort(key=lambda record: record.ident)
    return records


def leaderboard(repository, category, k):
    """Rank category members by descending uses, then ascending id."""
    records = [record for record in repository.records()
               if record.category == category]
    records.sort(key=lambda record: (-record.uses, record.ident))
    return records[:k]


def category_total(repository, category):
    """Count all rules in one measurement category."""
    total = 0
    for record in repository.records():
        if record.category == category:
            total += 1
    return total
