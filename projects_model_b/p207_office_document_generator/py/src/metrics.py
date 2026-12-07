"""Statistical rollups and canonical output formatting."""

from domain import score
from lexer import LexError, parse_id, parse_pairs


class MetricsError(Exception):
    """Inspection failure carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def percentile_index(count, percent):
    """Nearest-rank index for an integer percentage."""
    index = (count * percent + 99) // 100 - 1
    if index < 0:
        return 0
    if index > count - 1:
        return count - 1
    return index


def median_of(sorted_values):
    """Lower-middle median for even counts, exact middle for odd."""
    count = len(sorted_values)
    if count % 2 == 1:
        return sorted_values[count // 2]
    return (sorted_values[count // 2 - 1] + sorted_values[count // 2]) // 2


def summarize(registry):
    """Build the integer-only statistical rollup."""
    docs = registry.docs()
    count = len(docs)
    if count == 0:
        return {
            "count": 0, "total_words": 0, "mean_words": 0, "median_words": 0,
            "p90_words": 0, "outliers": 0, "total_score": 0, "mean_score": 0,
        }
    words = sorted(doc.words for doc in docs)
    total = 0
    for value in words:
        total += value
    mean = total // count
    outliers = 0
    for value in words:
        if value > 2 * mean:
            outliers += 1
    total_score = 0
    for doc in docs:
        total_score += score(doc)
    return {
        "count": count,
        "total_words": total,
        "mean_words": mean,
        "median_words": median_of(words),
        "p90_words": words[percentile_index(count, 90)],
        "outliers": outliers,
        "total_score": total_score,
        "mean_score": total_score // count,
    }


def apply_report(registry):
    """Render the count line plus the STAT aggregate line."""
    data = summarize(registry)
    return [
        "OK report count=%d" % data["count"],
        "STAT total_words=%d mean_words=%d median_words=%d p90_words=%d "
        "outliers=%d total_score=%d mean_score=%d" % (
            data["total_words"], data["mean_words"], data["median_words"],
            data["p90_words"], data["outliers"], data["total_score"],
            data["mean_score"],
        ),
    ]


def apply_inspect(registry, args):
    """Render a single document with audit versions."""
    try:
        pairs = parse_pairs(args, {"id"})
        if "id" not in pairs:
            raise LexError("syntax")
        doc_id = parse_id(pairs["id"])
    except LexError as exc:
        raise MetricsError("syntax" if str(exc) == "syntax" else "bad")
    doc = registry.get(doc_id)
    if doc is None:
        raise MetricsError("not_found")
    return [
        "OK inspect id=%s kind=%s style=%s words=%d tables=%d images=%d "
        "score=%d created=%d updated=%d" % (
            doc.doc_id, doc.kind, doc.style, doc.words, doc.tables, doc.images,
            score(doc), doc.created, doc.updated,
        ),
    ]
