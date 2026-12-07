"""Predicate filtering and deterministic top-K ranking."""


def matches(record, risk, min_score, max_score):
    """Check inclusive range and exact risk predicates."""
    value = record.score()
    if risk is not None and record.risk() != risk:
        return False
    if min_score is not None and value < min_score:
        return False
    if max_score is not None and value > max_score:
        return False
    return True


def ordering(record):
    """Sort key for score descending, then identifier ascending."""
    return (-record.score(), record.ident)


def select_records(records, top, risk=None, min_score=None, max_score=None):
    """Filter, sort and truncate records to top K."""
    candidates = [item for item in records
                  if matches(item, risk, min_score, max_score)]
    candidates.sort(key=ordering)
    if top <= 0:
        return []
    return candidates[:top]
