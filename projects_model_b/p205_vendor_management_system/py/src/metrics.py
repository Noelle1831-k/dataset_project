"""Statistical rollups, grouped aggregates and REPORT formatting."""

from domain import STATUS_ACTIVE, STATUS_PROBATION, STATUS_SUSPENDED
from lexer import decode_int

GROUP_KEYS = ("status", "tier", "category", "none")


def mean_of(values):
    """Non-negative integer floor mean."""
    total = 0
    for value in values:
        total += value
    if len(values) == 0:
        return 0
    return total // len(values)


def median_of(values):
    """Integer median using floor averaging for even counts."""
    if len(values) == 0:
        return 0
    data = sorted(values)
    mid = len(data) // 2
    if len(data) % 2 == 1:
        return data[mid]
    return (data[mid - 1] + data[mid]) // 2


def percentile_of(values, pct):
    """Nearest-rank percentile over a sorted integer sample."""
    if len(values) == 0:
        return 0
    data = sorted(values)
    index = ((len(data) - 1) * pct) // 100
    return data[index]


def group_key(vendor, group):
    """Bucket label for a vendor under the requested grouping."""
    if group == "status":
        return vendor.status
    if group == "tier":
        return "T" + str(vendor.tier)
    return vendor.category


def build_groups(reg, group):
    """Aggregate vendors into deterministic buckets."""
    buckets = {}
    for vendor in reg.ordered():
        key = group_key(vendor, group)
        bucket = buckets.get(key)
        if bucket is None:
            bucket = {"n": 0, "spend": 0, "perf": 0}
            buckets[key] = bucket
        bucket["n"] += 1
        bucket["spend"] += vendor.spend
        bucket["perf"] += vendor.perf()
    out = []
    for key in sorted(buckets.keys()):
        bucket = buckets[key]
        out.append((key, bucket["n"], bucket["spend"],
                    mean_of_values(bucket["perf"], bucket["n"])))
    return out


def mean_of_values(total, count):
    """Floor mean from a pre-accumulated numerator."""
    if count == 0:
        return 0
    return total // count


def handle_report(reg, jrn, tok):
    """REPORT [group=status|tier|category] [top=<k>]."""
    if len(tok["pos"]) != 0:
        return ["ERR SYNTAX report takes options only"]
    for key in sorted(tok["kv"].keys()):
        if key not in ("group", "top"):
            return ["ERR ARG unknown option " + key]
    group = tok["kv"].get("group", "none")
    if group not in GROUP_KEYS:
        return ["ERR ARG unknown group " + group]
    top = 0
    if "top" in tok["kv"]:
        ok, number = decode_int(tok["kv"]["top"], 1, 100)
        if not ok:
            return ["ERR RANGE top out of range"]
        top = number
    if reg.count() == 0:
        return ["ERR EMPTY no vendors registered"]
    vendors = reg.ordered()
    perf_values = []
    risk_values = []
    for vendor in vendors:
        perf_values.append(vendor.perf())
        risk_values.append(vendor.risk())
    stat = jrn.summary()
    head = ("OK REPORT vendors=" + str(reg.count()) + " spend_total="
            + str(reg.total_spend) + " perf_mean=" + str(mean_of(perf_values))
            + " perf_median=" + str(median_of(perf_values)) + " perf_p90="
            + str(percentile_of(perf_values, 90)) + " risk_mean="
            + str(mean_of(risk_values)) + " active="
            + str(reg.status_counts[STATUS_ACTIVE]) + " probation="
            + str(reg.status_counts[STATUS_PROBATION]) + " suspended="
            + str(reg.status_counts[STATUS_SUSPENDED]))
    lines = [head]
    lines.append("JOURNAL pushed=" + str(stat["pushed"]) + " depth="
                 + str(stat["depth"]) + " rollbacks=" + str(stat["rollbacks"])
                 + " last=" + stat["last"])
    if group != "none":
        rows = build_groups(reg, group)
        rows.sort(key=lambda row: (-row[1], row[0]))
        if top > 0:
            rows = rows[:top]
        for key, count, spend, perf in rows:
            lines.append("G key=" + key + " n=" + str(count) + " spend="
                         + str(spend) + " perf_mean=" + str(perf))
    return lines
