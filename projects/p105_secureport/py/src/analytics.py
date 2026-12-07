"""Aggregate telemetry: counters, integer mean/median and deviation outliers."""

import store

OUTLIER_SLOPE = 5
OUTLIER_BASE = 3


def totals(registry):
    allow = 0
    block = 0
    hits = 0
    denied = 0
    nbytes = 0
    for item in store.all_ports(registry):
        if item["action"] == "ALLOW":
            allow += 1
        else:
            block += 1
        hits += item["hits"]
        denied += item["denied"]
        nbytes += item["bytes"]
    return allow, block, hits, denied, nbytes


def mean_score(registry):
    items = store.all_ports(registry)
    if not items:
        return 0
    total = 0
    for item in items:
        total += item["score"]
    return total // len(items)


def median_score(registry):
    scores = []
    for item in store.all_ports(registry):
        scores.append(item["score"])
    scores.sort()
    size = len(scores)
    if size == 0:
        return 0
    mid = size // 2
    if size % 2 == 1:
        return scores[mid]
    return (scores[mid - 1] + scores[mid]) // 2


def outlier_count(registry, mean):
    count = 0
    for item in store.all_ports(registry):
        diff = item["score"] - mean
        if diff < 0:
            diff = -diff
        if diff * OUTLIER_SLOPE > mean * OUTLIER_BASE:
            count += 1
    return count


def stats(registry):
    allow, block, hits, denied, nbytes = totals(registry)
    mean = mean_score(registry)
    median = median_score(registry)
    outliers = outlier_count(registry, mean)
    ports = store.count_ports(registry)
    line = (
        f"STATS {ports} {allow} {block} {hits} {denied} {nbytes} "
        f"{mean} {median} {outliers}"
    )
    return [line]
