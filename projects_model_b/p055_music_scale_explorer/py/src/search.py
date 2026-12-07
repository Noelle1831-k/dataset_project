"""Predicate filtering, multi-key ordering, and bounded result slicing."""

from functools import cmp_to_key

SORT_FIELDS = ("id", "name", "rating", "span", "degrees", "unique")


def field_value(scale, field):
    """Read the sortable scalar associated with a field name."""
    if field == "id":
        return scale.scale_id
    if field == "name":
        return scale.name
    if field == "rating":
        return scale.rating
    if field == "span":
        return scale.span()
    if field == "degrees":
        return scale.degrees()
    return scale.unique_count()


def compare_scales(left, right, field, descending):
    """Compare by requested field, then by id ascending for stability."""
    if field == "id":
        if left.scale_id == right.scale_id:
            return 0
        result = -1 if left.scale_id < right.scale_id else 1
        return -result if descending else result
    a = field_value(left, field)
    b = field_value(right, field)
    if a != b:
        result = -1 if a < b else 1
        return -result if descending else result
    if left.scale_id == right.scale_id:
        return 0
    return -1 if left.scale_id < right.scale_id else 1


def select_scales(scales, criteria):
    """Apply inclusive root, degree, and rating predicates."""
    chosen = []
    for scale in scales:
        if criteria["root"] is not None and scale.root != criteria["root"]:
            continue
        if scale.degrees() < criteria["min_deg"]:
            continue
        if scale.degrees() > criteria["max_deg"]:
            continue
        if scale.rating < criteria["min_rating"]:
            continue
        if scale.rating > criteria["max_rating"]:
            continue
        chosen.append(scale)
    return chosen


def filter_scales(registry, criteria, sort_field, descending, limit):
    """Return matched count and the sorted, limited result slice."""
    matched = select_scales(registry.all_scales(), criteria)
    ordered = sorted(
        matched,
        key=cmp_to_key(
            lambda a, b: compare_scales(a, b, sort_field, descending)
        ),
    )
    if limit > 0:
        ordered = ordered[:limit]
    return len(matched), ordered


def top_scale(scales):
    """Pick the highest rating with the smallest id as tie-break."""
    if not scales:
        return None
    best = scales[0]
    for scale in scales[1:]:
        if scale.rating > best.rating:
            best = scale
        elif scale.rating == best.rating and scale.scale_id < best.scale_id:
            best = scale
    return best
