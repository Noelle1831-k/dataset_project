"""Predicate scans, metric ordering and deterministic leaderboards."""

from domain import metric_is_valid
from lexer import CommandError, decode_int, decode_label, reject_unknown
from metrics import metric_value, summarize


def filter_datasets(registry, params):
    """Select datasets by metadata and summary predicates."""
    reject_unknown(
        params,
        {"group", "min_count", "max_missing_bp", "min_mean_x100"},
    )
    group = decode_label(params["group"]) if "group" in params else None
    min_count = decode_int(params["min_count"], "min_count", 0, 20000) if "min_count" in params else 0
    max_missing = decode_int(params["max_missing_bp"], "max_missing_bp", 0, 10000) if "max_missing_bp" in params else 10000
    min_mean = decode_int(params["min_mean_x100"], "min_mean_x100", -100000000000, 100000000000) if "min_mean_x100" in params else -100000000000
    lines = []
    matched = 0
    for dataset in registry.all_sorted():
        stats = summarize(dataset)
        if group is not None and dataset.group != group:
            continue
        if stats["count"] < min_count or stats["missing_bp"] > max_missing:
            continue
        if stats["mean_x100"] < min_mean:
            continue
        lines.append(
            "FILTER id={} name={} group={} count={} missing_bp={} mean_x100={}".format(
                dataset.ident,
                dataset.name,
                dataset.group,
                stats["count"],
                stats["missing_bp"],
                stats["mean_x100"],
            )
        )
        matched += 1
    lines.append("OK FILTER matched={}".format(matched))
    return lines


def rank_datasets(registry, params):
    """Order datasets by a descending integer metric, id-breaking ties."""
    reject_unknown(params, {"metric", "top"})
    if "metric" not in params:
        raise CommandError("BAD_ARG")
    metric = params["metric"].lower()
    if not metric_is_valid(metric):
        raise CommandError("BAD_ARG")
    top = decode_int(params["top"], "top", 1, 100) if "top" in params else 3
    ranked = []
    for dataset in registry.all_sorted():
        stats = summarize(dataset)
        ranked.append((metric_value(stats, metric), dataset.ident))
    ranked.sort(key=lambda pair: (-pair[0], pair[1]))
    chosen = ranked[:top]
    lines = []
    for index, pair in enumerate(chosen, 1):
        lines.append("RANK pos={} id={} metric={} value={}".format(index, pair[1], metric, pair[0]))
    lines.append("OK RANK ranked={}".format(len(chosen)))
    return lines
