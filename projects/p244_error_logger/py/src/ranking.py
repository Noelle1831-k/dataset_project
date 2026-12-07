"""Deterministic scoring and multi-key top-K ranking."""

from parser import parse_pos_id, valid_slug, severity_weight


def record_score(rec):
    weight = severity_weight(rec["sev"])
    base = weight * 100
    if rec["status"] == "open":
        base += 50
    tags = len(rec["tags"])
    if tags > 5:
        tags = 5
    base += tags * 10
    return base


def rank_key(rec):
    return (-record_score(rec), -rec["ts"], rec["id"])


def sort_records(records):
    ordered = sorted(records, key=rank_key)
    return ordered


def best_record(records):
    if len(records) == 0:
        return None
    return sort_records(records)[0]


def cmd_rank(store, tokens):
    if len(tokens) != 3:
        return ["ERR ARG"]
    project = tokens[1]
    if project != "*" and not valid_slug(project, 32):
        return ["ERR PROJ"]
    limit = parse_pos_id(tokens[2])
    if limit is None or limit > 1000:
        return ["ERR ARG"]
    pool = []
    for rid in store.ids():
        rec = store.get(rid)
        if project != "*" and rec["project"] != project:
            continue
        pool.append(rec)
    ordered = sort_records(pool)
    shown = len(ordered)
    if shown > limit:
        shown = limit
    lines = ["RANK " + str(shown)]
    pos = 1
    for index in range(shown):
        rec = ordered[index]
        lines.append(str(pos) + " " + str(rec["id"]) + " " + str(record_score(rec)))
        pos += 1
    return lines
