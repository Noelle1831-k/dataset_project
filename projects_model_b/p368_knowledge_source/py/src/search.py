"""Predicate filtering and deterministic multi-key source ordering."""

from functools import cmp_to_key


def matching_sources(records, filters):
    """Apply category, quality floor, and page ceiling predicates."""
    category = filters.get("category")
    minimum = filters.get("min_quality")
    ceiling = filters.get("max_pages")
    selected = []
    for source in records:
        if category is not None and source.category.lower() != category.lower():
            continue
        if minimum is not None and source.quality < minimum:
            continue
        if ceiling is not None and source.pages > ceiling:
            continue
        selected.append(source)
    return selected


def compare_sources(left, right, field, order):
    """Compare by the requested primary key, then by id ascending."""
    if field == "pages":
        first, second = left.pages, right.pages
    elif field == "quality":
        first, second = left.quality, right.quality
    elif field == "title":
        first, second = left.title.lower(), right.title.lower()
    elif field == "category":
        first, second = left.category.lower(), right.category.lower()
    else:
        first, second = left.ident.lower(), right.ident.lower()
    if first != second:
        result = -1 if first < second else 1
        return result if order == "asc" else -result
    if field == "id":
        return 0
    left_id, right_id = left.ident.lower(), right.ident.lower()
    if left_id == right_id:
        return 0
    return -1 if left_id < right_id else 1


def ordered_sources(records, sort_field, order, limit):
    """Filter-independent stable sort with an id tie-breaker."""
    ranked = sorted(records, key=cmp_to_key(lambda a, b: compare_sources(a, b, sort_field, order)))
    if limit is not None:
        return ranked[:limit]
    return ranked


def search_sources(records, filters, sort_field="id", order="asc", limit=None):
    selected = matching_sources(records, filters)
    return ordered_sources(selected, sort_field, order, limit)
