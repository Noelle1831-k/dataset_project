"""Aggregate statistics, integer medians and per-project summaries."""

from parser import valid_slug, severity_weight
from ranking import record_score, best_record


def gather(store, project):
    pool = []
    for rid in store.ids():
        rec = store.get(rid)
        if project != "*" and rec["project"] != project:
            continue
        pool.append(rec)
    return pool


def median_weight(weights):
    total = len(weights)
    if total == 0:
        return 0
    middle = total // 2
    if total % 2 == 1:
        return weights[middle]
    low = weights[middle - 1]
    high = weights[middle]
    return (low + high) // 2


def cmd_stats(store, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    project = tokens[1]
    if project != "*" and not valid_slug(project, 32):
        return ["ERR PROJ"]
    pool = gather(store, project)
    counters = {"open": 0, "resolved": 0}
    sumw = 0
    maxw = 0
    tagged = 0
    weights = []
    for rec in pool:
        weight = severity_weight(rec["sev"])
        sumw += weight
        if weight > maxw:
            maxw = weight
        if len(rec["tags"]) > 0:
            tagged += 1
        weights.append(weight)
        if rec["status"] == "open":
            counters["open"] += 1
        else:
            counters["resolved"] += 1
    total = len(pool)
    weights.sort()
    if total == 0:
        meanw = 0
    else:
        meanw = sumw // total
    medianw = median_weight(weights)
    head = "STATS " + str(total) + " " + str(counters["open"]) + " "
    head += str(counters["resolved"]) + " " + str(sumw) + " " + str(meanw) + " "
    head += str(medianw) + " " + str(maxw) + " " + str(tagged)
    lines = [head]
    top = best_record(pool)
    if top is None:
        lines.append("TOP -1 0")
    else:
        lines.append("TOP " + str(top["id"]) + " " + str(record_score(top)))
    names = []
    for rec in pool:
        if rec["project"] not in names:
            names.append(rec["project"])
    names.sort()
    for name in names:
        count = 0
        opened = 0
        for rec in pool:
            if rec["project"] != name:
                continue
            count += 1
            if rec["status"] == "open":
                opened += 1
        lines.append("P " + name + " " + str(count) + " " + str(opened))
    return lines
