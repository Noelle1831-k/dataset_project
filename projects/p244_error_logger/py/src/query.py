"""Read-only lookups, filtered scans and predicate matching."""

from parser import parse_pos_id, valid_slug, severity_weight, valid_status, valid_tag


def cmd_get(store, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    rid = parse_pos_id(tokens[1])
    if rid is None:
        return ["ERR ID"]
    rec = store.get(rid)
    if rec is None:
        return ["ERR NOENT"]
    if len(rec["tags"]) == 0:
        tags = "-"
    else:
        tags = ",".join(rec["tags"])
    line = "ID " + str(rid) + " " + rec["project"] + " " + rec["module"]
    line += " " + rec["sev"] + " " + str(rec["ts"]) + " " + rec["status"]
    line += " " + str(len(rec["tags"])) + " " + tags + " " + rec["msg"]
    return [line]


def cmd_query(store, tokens):
    if len(tokens) != 5:
        return ["ERR ARG"]
    project = tokens[1]
    sev = tokens[2]
    status = tokens[3]
    tag = tokens[4]
    if project != "*" and not valid_slug(project, 32):
        return ["ERR PROJ"]
    if sev != "*" and severity_weight(sev) < 1:
        return ["ERR SEV"]
    if status != "*" and not valid_status(status):
        return ["ERR STATE"]
    if tag != "*" and not valid_tag(tag):
        return ["ERR TAG"]
    ids = store.filter_ids(project, sev, status, tag)
    lines = ["COUNT " + str(len(ids))]
    for rid in ids:
        rec = store.get(rid)
        lines.append(str(rid) + " " + rec["sev"] + " " + str(rec["ts"]) + " " + rec["status"])
    return lines


def match_record(rec, project, sev, status):
    if project != "*" and rec["project"] != project:
        return False
    if sev != "*" and rec["sev"] != sev:
        return False
    if status != "*" and rec["status"] != status:
        return False
    return True


def scan_open(store, project):
    out = []
    for rid in store.ids():
        rec = store.get(rid)
        if rec["status"] != "open":
            continue
        if not match_record(rec, project, "*", "*"):
            continue
        out.append(rid)
    return out
