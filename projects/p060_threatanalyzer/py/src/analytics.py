"""Integer aggregate statistics and deterministic report formatting."""

import parser


def mean_floor(total, count):
    if count <= 0:
        return 0
    return total // count


def median_confidence(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def collect(store):
    total = store.count()
    open_count = 0
    high_count = 0
    severity_sum = 0
    confidence_sum = 0
    confidences = []
    for record in store.items:
        if record["status"] == 0:
            open_count += 1
        if record["severity"] >= 4 and record["confidence"] >= 8000:
            high_count += 1
        severity_sum += record["severity"]
        confidence_sum += record["confidence"]
        confidences.append(record["confidence"])
    return {
        "total": total,
        "open": open_count,
        "high": high_count,
        "avg_sev_x100": mean_floor(severity_sum * 100, total),
        "avg_conf": mean_floor(confidence_sum, total),
        "median_conf": median_confidence(confidences),
    }


def stats(store, args):
    if not parser.exact_args(args, 0):
        return ["ERR ARGS"]
    result = collect(store)
    line = "STATS {total} {open} {high} {avg_sev_x100} {avg_conf} {median_conf}"
    return [line.format(**result)]
