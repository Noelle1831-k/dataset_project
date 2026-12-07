"""Predicate scans, multi-key ordering and bounded result rendering."""
import functools


def compare_records(left, right, sort_key, order):
    """Compare by the chosen field, then always by ascending id."""
    if sort_key == "size":
        left_value, right_value = left.size, right.size
    elif sort_key == "kind":
        left_value, right_value = left.kind, right.kind
    elif sort_key == "name":
        left_value, right_value = left.name, right.name
    else:
        left_value, right_value = left.fid, right.fid
    if left_value != right_value:
        result = -1 if left_value < right_value else 1
        return result if order == "asc" else -result
    if left.fid == right.fid:
        return 0
    return -1 if left.fid < right.fid else 1


def scan(records, kind, min_size, max_size, folder, sort_key, order, limit):
    """Filter inclusively, sort deterministically and apply a top-K bound."""
    matched = []
    for record in records:
        if kind != "all" and record.kind != kind:
            continue
        if folder != "all" and record.folder != folder:
            continue
        if record.size < min_size or record.size > max_size:
            continue
        matched.append(record)
    comparator = functools.cmp_to_key(
        lambda left, right: compare_records(left, right, sort_key, order))
    ordered = sorted(matched, key=comparator)
    shown = ordered[:limit]
    return shown, len(ordered)


def render_result(records, total):
    """Render the filter header and FILE rows."""
    lines = ["RESULT count=%d total=%d" % (len(records), total)]
    for record in records:
        lines.append("FILE id=%s name=%s kind=%s size=%d folder=%s" %
                     (record.fid, record.name, record.kind, record.size, record.folder))
    return lines
