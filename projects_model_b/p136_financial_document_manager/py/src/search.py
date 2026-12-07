"""Predicate filtering, stable multi-key ordering, and category ranking."""

from domain import status_for

SORT_KEYS = {"amount_desc", "amount_asc", "security_desc", "id_asc"}


def _sort_key(mode):
    if mode == "amount_desc":
        return lambda doc: (-doc.amount, doc.doc_id)
    if mode == "amount_asc":
        return lambda doc: (doc.amount, doc.doc_id)
    if mode == "security_desc":
        return lambda doc: (-doc.security, doc.doc_id)
    return lambda doc: (doc.doc_id,)


def filter_records(records, category, minimum, maximum, security, mode, limit):
    """Apply inclusive predicates, then deterministic sort and top-K cap."""
    selected = []
    for doc in records:
        if category != "*" and doc.category != category:
            continue
        if doc.amount < minimum or doc.amount > maximum:
            continue
        if doc.security < security:
            continue
        selected.append(doc)
    selected.sort(key=_sort_key(mode))
    if limit > 0:
        selected = selected[:limit]
    return selected


def category_totals(records, day):
    """Aggregate non-expired amount and counts by category."""
    groups = {}
    for doc in records:
        if status_for(doc, day) == "EXPIRED":
            continue
        entry = groups.get(doc.category)
        if entry is None:
            groups[doc.category] = [1, doc.amount]
        else:
            entry[0] += 1
            entry[1] += doc.amount
    ranking = [(name, value[0], value[1]) for name, value in groups.items()]
    ranking.sort(key=lambda item: (-item[2], item[0]))
    return ranking


def top_categories(records, day, top_k):
    """Return the highest-value categories with name-based tie breaks."""
    return category_totals(records, day)[:top_k]
