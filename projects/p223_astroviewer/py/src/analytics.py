"""Aggregate catalogue statistics and deterministic report formatting."""

from parser import KINDS
from store import idiv


def kind_counts(catalog):
    """Per-kind population in canonical KINDS order."""
    counts = {}
    for kind in KINDS:
        counts[kind] = 0
    for oid in catalog.ids():
        obj = catalog.find(oid)
        if obj is None:
            continue
        if obj["kind"] in counts:
            counts[obj["kind"]] += 1
    return counts


def magnitude_summary(catalog):
    """Return (count, mean, median) using truncating integer division."""
    mags = []
    total = 0
    for oid in catalog.ids():
        obj = catalog.find(oid)
        if obj is None:
            continue
        mags.append(obj["mag"])
        total += obj["mag"]
    if not mags:
        return 0, 0, 0
    mags.sort()
    count = len(mags)
    mean = idiv(total, count)
    mid = count // 2
    if count % 2 == 1:
        median = mags[mid]
    else:
        median = idiv(mags[mid - 1] + mags[mid], 2)
    return count, mean, median


def brightest_id(catalog):
    """Lowest magnitude, ties resolved by the smaller id."""
    best = None
    for oid in catalog.ids():
        obj = catalog.find(oid)
        if obj is None:
            continue
        if best is None:
            best = obj
            continue
        if obj["mag"] < best["mag"]:
            best = obj
        elif obj["mag"] == best["mag"] and obj["id"] < best["id"]:
            best = obj
    if best is None:
        return "none"
    return str(best["id"])


def outlier_count(catalog, band):
    """Objects whose magnitude falls outside the given inclusive band."""
    if band is None:
        return 0
    lo, hi = band
    n = 0
    for oid in catalog.ids():
        obj = catalog.find(oid)
        if obj is None:
            continue
        if obj["mag"] < lo or obj["mag"] > hi:
            n += 1
    return n


def stats_line(catalog):
    """Render the STATS response in one deterministic line."""
    counts = kind_counts(catalog)
    count, mean, median = magnitude_summary(catalog)
    parts = ["STATS", "count=%d" % count]
    for kind in KINDS:
        parts.append("%s=%d" % (kind, counts[kind]))
    parts.append("mean=%d" % mean)
    parts.append("median=%d" % median)
    parts.append("brightest=%s" % brightest_id(catalog))
    return " ".join(parts)
