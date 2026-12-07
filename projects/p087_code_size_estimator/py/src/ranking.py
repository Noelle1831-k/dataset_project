"""Deterministic multi-key ranking of file records."""

from store import code_lines


def metric_value(entry, metric):
    code = code_lines(entry)
    if metric == "loc":
        return entry["loc"]
    if metric == "code":
        return code
    if metric == "blank":
        return entry["blank"]
    if metric == "comment":
        return entry["comment"]
    if metric == "cplx":
        return entry["cplx"]
    if metric == "density":
        return code * 10000 // entry["loc"]
    return entry["cplx"] * 100 // entry["loc"]


def rank(store, k, metric):
    entries = list(store.all_entries())
    entries.sort(key=lambda entry: (-metric_value(entry, metric), entry["id"]))
    return entries[:k]


def format_rank(entries, metric):
    if not entries:
        return "OK RANK 0"
    parts = []
    for entry in entries:
        parts.append(entry["id"] + ":" + str(metric_value(entry, metric)))
    return "OK RANK " + str(len(entries)) + " " + " ".join(parts)
