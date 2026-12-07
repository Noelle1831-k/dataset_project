"""Predicate filtering and deterministic multi-key ranking."""


def select_documents(documents, lang=None, grade=None):
    """Apply optional language and grade predicates in insertion order.

    The predicate order is fixed so callers always see a deterministic walk.
    """
    selected = []
    for document in documents:
        if lang is not None and document.lang != lang:
            continue
        if grade is not None and document.grade != grade:
            continue
        selected.append(document)
    return selected


def rank_documents(documents):
    """Sort by descending integer score, then ascending identifier."""
    return sorted(documents, key=lambda item: (-item.score, item.ident))


def take_top(documents, limit):
    """Clamp a ranking to a non-negative integer prefix."""
    if limit <= 0:
        return []
    return list(documents[:limit])
