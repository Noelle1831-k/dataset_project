"""Aggregate statistics, report formatting and integer-safe measures."""

from parser import tier_of
from ranking import rank_all, worst_tier


def median_bp(lesions):
    if not lesions:
        return 0
    values = sorted([lesion.sev_bp for lesion in lesions])
    n = len(values)
    mid = n // 2
    if n % 2 == 1:
        return values[mid]
    pair = values[mid - 1] + values[mid]
    return pair // 2


def mean_bp(lesions):
    if not lesions:
        return 0
    total = 0
    for lesion in lesions:
        total += lesion.sev_bp
    return total // len(lesions)


def count_critical(lesions):
    total = 0
    for lesion in lesions:
        if lesion.sev_bp >= 8000:
            total += 1
    return total


def count_malignant(lesions):
    total = 0
    for lesion in lesions:
        if lesion.malignant == 1:
            total += 1
    return total


def extremes(lesions):
    if not lesions:
        return (0, 0)
    high = lesions[0].sev_bp
    low = lesions[0].sev_bp
    for lesion in lesions:
        if lesion.sev_bp > high:
            high = lesion.sev_bp
        if lesion.sev_bp < low:
            low = lesion.sev_bp
    return (high, low)


def top_region(store):
    counts = {}
    for sid in store.order:
        study = store.studies.get(sid)
        if study is None:
            continue
        counts[study.region] = counts.get(study.region, 0) + 1
    if not counts:
        return ("NONE", 0)
    best = "NONE"
    best_n = -1
    for region in sorted(counts.keys()):
        n = counts[region]
        if n > best_n:
            best = region
            best_n = n
    return (best, best_n)


def cmd_stats(store):
    lesions = store.all_lesions()
    high, low = extremes(lesions)
    region, region_n = top_region(store)
    parts = [
        "STUDIES " + str(len(store.order)),
        "LESIONS " + str(len(lesions)),
        "CRITICAL " + str(count_critical(lesions)),
        "MALIGNANT " + str(count_malignant(lesions)),
        "MEAN_SEV " + str(mean_bp(lesions)),
        "MEDIAN_SEV " + str(median_bp(lesions)),
        "MAX_SEV " + str(high),
        "MIN_SEV " + str(low),
        "TOP_REGION " + region + " " + str(region_n),
    ]
    return "\n".join(parts)


def cmd_report(store, args):
    if len(args) != 1:
        return "ERR ARG"
    sid = args[0]
    study = store.studies.get(sid)
    if study is None:
        return "ERR NO_STUDY"
    lesions = store.lesions_of(sid)
    high, low = extremes(lesions)
    tier = worst_tier(lesions)
    lines = [
        "REPORT " + sid + " " + study.modality + " " + study.region,
        "  LEGIONS " + str(len(lesions)),
        "  CRITICAL " + str(count_critical(lesions)),
        "  MALIGNANT " + str(count_malignant(lesions)),
        "  MEAN " + str(mean_bp(lesions)),
        "  MAX " + str(high),
        "  RISK " + tier,
    ]
    return "\n".join(lines)
