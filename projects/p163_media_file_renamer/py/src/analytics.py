"""Aggregate catalogue statistics: totals, integer mean and lower median."""

import parser as pr


def summarize(items):
    total = len(items)
    total_size = 0
    total_dur = 0
    oldest = 0
    newest = 0
    durs = []
    for rec in items:
        total_size += rec["size"]
        total_dur += rec["dur"]
        durs.append(rec["dur"])
        if oldest == 0 or rec["date"] < oldest:
            oldest = rec["date"]
        if rec["date"] > newest:
            newest = rec["date"]
    return total, total_size, total_dur, durs, oldest, newest


def stats(store):
    total, total_size, total_dur, durs, oldest, newest = summarize(store.items)
    mean = 0
    median = 0
    if total > 0:
        mean = total_size // total
        durs.sort()
        median = durs[(total - 1) // 2]
    return "OK STATS %d %d %d %d %d %d %d %d %d %d" % (
        total,
        total_size,
        total_dur,
        mean,
        median,
        store.kind_count("IMG"),
        store.kind_count("VID"),
        store.kind_count("AUD"),
        oldest,
        newest,
    )
