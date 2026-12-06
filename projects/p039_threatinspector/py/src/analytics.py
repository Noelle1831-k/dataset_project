"""Aggregate statistics and fixed report formatting."""

import parser

CLASS_ORDER = ("clean", "pup", "suspicious", "malware", "ransomware")


def median_of(scores):
    n = len(scores)
    mid = n // 2
    if n % 2 == 1:
        return scores[mid]
    return (scores[mid - 1] + scores[mid]) // 2


def mean_of(scores):
    total = 0
    for value in scores:
        total += value
    return total // len(scores)


def class_counts(st):
    counts = {}
    for cls in CLASS_ORDER:
        counts[cls] = 0
    for rec in st.all():
        counts[rec.cls] += 1
    return counts


def summary_line(st):
    scores = st.scores()
    if not scores:
        return "STATS count=0 avg=0 median=0 max=0 min=0 quarantined=0"
    scores.sort()
    quarantined = 0
    for rec in st.all():
        if rec.quarantined:
            quarantined += 1
    return ("STATS count=" + str(len(scores)) +
            " avg=" + str(mean_of(scores)) +
            " median=" + str(median_of(scores)) +
            " max=" + str(scores[-1]) +
            " min=" + str(scores[0]) +
            " quarantined=" + str(quarantined))


def class_line(st):
    counts = class_counts(st)
    parts = []
    for cls in CLASS_ORDER:
        parts.append(cls + "=" + str(counts[cls]))
    return "CLASS " + " ".join(parts)


def cmd_stats(tokens, st):
    if not parser.validate_arity(tokens, 1):
        return parser.error_line("ARG_COUNT")
    return [summary_line(st), class_line(st)]
