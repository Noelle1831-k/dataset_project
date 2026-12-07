"""Predicate filtering, range scans and deterministic top-K ranking."""

from lexer import LexError, decode_int
from metrics import compute_stats, format_filter_row, format_rank_row, metric_value


def evaluate_registry(registry):
    """Pair every live dataset with freshly computed statistics."""
    return [(dataset, compute_stats(dataset)) for dataset in registry.all()]


def filter_datasets(registry, args):
    """Return inclusive score-range matches sorted by score then id."""
    allowed = {"min_score", "max_score", "limit"}
    for key in args:
        if key not in allowed:
            raise LexError("SYNTAX")
    if "min_score" not in args:
        raise LexError("BAD_ARG")
    minimum = decode_int(args["min_score"], 0, 10000)
    maximum = decode_int(args.get("max_score", "10000"), 0, 10000)
    limit = decode_int(args.get("limit", "10"), 1, 64)
    if minimum > maximum:
        raise LexError("BAD_ARG")
    rows = []
    for dataset, stats in evaluate_registry(registry):
        if minimum <= stats["max_score"] <= maximum:
            rows.append((dataset, stats))
    rows.sort(key=lambda pair: (-pair[1]["max_score"], pair[0].ident))
    count = len(rows)
    lines = [format_filter_row(dataset, stats) for dataset, stats in rows[:limit]]
    lines.append("FILTER count=%d" % count)
    return lines


def rank_datasets(registry, args):
    """Return top-K rows with id ascending as the deterministic tie-break."""
    allowed = {"k", "by"}
    for key in args:
        if key not in allowed:
            raise LexError("SYNTAX")
    k = decode_int(args.get("k", "5"), 1, 64)
    mode = args.get("by", "max")
    if mode not in ("max", "rate", "anomalies"):
        raise LexError("BAD_ARG")
    rows = evaluate_registry(registry)
    rows.sort(key=lambda pair: (-metric_value(pair[1], mode), pair[0].ident))
    lines = [
        format_rank_row(position + 1, dataset, stats, mode)
        for position, (dataset, stats) in enumerate(rows[:k])
    ]
    lines.append("RANK count=%d" % len(rows))
    return lines
