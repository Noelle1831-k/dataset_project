"""Statistical rollups and canonical output rendering."""
from domain import LANDMARK_THRESHOLD
from lexer import LexError, check_keys

REPORT_KEYS = {"group"}


def integer_mean(values):
    """Return the non-negative floor mean without float arithmetic."""
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median(values):
    """Return the middle value or floor average of the two middle values."""
    ordered = sorted(values)
    size = len(ordered)
    middle = size // 2
    if size % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def nearest_rank_p90(values):
    """Return the nearest-rank 90th percentile using integer index math."""
    ordered = sorted(values)
    rank = ((90 * len(ordered)) + 99) // 100 - 1
    if rank < 0:
        rank = 0
    if rank >= len(ordered):
        rank = len(ordered) - 1
    return ordered[rank]


def render_search(matched, rows):
    """Format the search header and all selected canonical rows."""
    lines = ["SEARCH matched={} shown={}".format(matched, len(rows))]
    for item in rows:
        lines.append(item.line())
    return lines


def build_report(registry, fields):
    """Aggregate items by region or medium and render sorted GROUP rows."""
    try:
        check_keys(fields, REPORT_KEYS)
        group = fields.get("group", "region")
        if group not in ("region", "medium"):
            raise LexError("group")
        buckets = {}
        alerts = 0
        for item in registry.all_items():
            if item.score >= LANDMARK_THRESHOLD:
                alerts += 1
            key = item.region if group == "region" else item.medium
            buckets.setdefault(key, []).append(item)
        lines = ["REPORT group={} groups={} alerts={}".format(group, len(buckets), alerts)]
        for key in sorted(buckets):
            bucket = buckets[key]
            scores = [item.score for item in bucket]
            top = min(bucket, key=lambda row: (-row.score, row.ident))
            lines.append(
                "GROUP key={} count={} mean={} median={} p90={} top={}".format(
                    key, len(bucket), integer_mean(scores), median(scores),
                    nearest_rank_p90(scores), top.ident
                )
            )
        return True, lines
    except LexError:
        return False, ["ERR BAD_ARG"]
