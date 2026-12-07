"""Create, update, delete and bulk rename transitions with full validation."""

import parser as pr


def parse_metric(token, low, high):
    value = pr.parse_int(token)
    if value is None:
        raise pr.CmdError("ARG")
    if value < low or value > high:
        raise pr.CmdError("RANGE")
    return value


def build_record(args):
    pr.arity(args, 6)
    mid, name, kind, dur, size, date = args
    if not pr.valid_id(mid):
        raise pr.CmdError("ID")
    if not pr.valid_name(name):
        raise pr.CmdError("NAME")
    if not pr.valid_kind(kind):
        raise pr.CmdError("KIND")
    dur_v = parse_metric(dur, 0, pr.DUR_MAX)
    size_v = parse_metric(size, 0, pr.SIZE_MAX)
    date_v = parse_metric(date, pr.DATE_MIN, pr.DATE_MAX)
    return {
        "id": mid,
        "name": name,
        "kind": kind,
        "dur": dur_v,
        "size": size_v,
        "date": date_v,
    }


def add_media(store, args):
    rec = build_record(args)
    if store.find(rec["id"]) is not None:
        raise pr.CmdError("DUP")
    if store.name_owner(rec["name"]) is not None:
        raise pr.CmdError("DUP")
    store.insert(rec)
    return "OK ADD %s %d" % (rec["id"], store.count())


def field_value(field, token, current):
    if field == "name":
        if not pr.valid_name(token):
            raise pr.CmdError("NAME")
        return token
    if field == "kind":
        if not pr.valid_kind(token):
            raise pr.CmdError("KIND")
        return token
    if field == "dur":
        return parse_metric(token, 0, pr.DUR_MAX)
    if field == "size":
        return parse_metric(token, 0, pr.SIZE_MAX)
    return parse_metric(token, pr.DATE_MIN, pr.DATE_MAX)


def update_media(store, args):
    pr.arity(args, 3)
    mid, field, token = args
    rec = store.find(mid)
    if rec is None:
        raise pr.CmdError("NOID")
    if not pr.valid_field(field):
        raise pr.CmdError("FIELD")
    value = field_value(field, token, rec[field])
    if field == "name" and store.name_owner(value, mid) is not None:
        raise pr.CmdError("DUP")
    rec[field] = value
    return "OK UPD %s %d" % (mid, store.count())


def delete_media(store, args):
    pr.arity(args, 1)
    removed = store.remove(args[0])
    if removed is None:
        raise pr.CmdError("NOID")
    return "OK DEL %s %d" % (args[0], store.count())


def split_name(name):
    cut = name.rfind(".")
    if cut <= 0:
        return name, ""
    return name[:cut], name[cut:]


def plan_rename(store, args):
    pr.arity(args, 5)
    prefix = pr.decode_optional(args[0])
    suffix = pr.decode_optional(args[1])
    for part in (prefix, suffix):
        if len(part) > 12:
            raise pr.CmdError("RANGE")
        for ch in part:
            if ch not in pr.ID_CHARS:
                raise pr.CmdError("ID")
    start = pr.parse_int(args[2])
    step = pr.parse_int(args[3])
    if start is None or step is None:
        raise pr.CmdError("ARG")
    if start < 0 or start > 100000 or step < 1 or step > 1000:
        raise pr.CmdError("RANGE")
    kind = args[4]
    if kind != "ALL" and not pr.valid_kind(kind):
        raise pr.CmdError("KIND")
    matches = store.by_kind(kind)
    matched_ids = set()
    for rec in matches:
        matched_ids.add(rec["id"])
    plan = []
    seen = {}
    for pos in range(len(matches)):
        rec = matches[pos]
        stem, ext = split_name(rec["name"])
        fresh = prefix + stem + "_" + str(start + pos * step) + suffix + ext
        if len(fresh) > pr.NAME_MAX:
            raise pr.CmdError("RANGE")
        owner = store.name_owner(fresh)
        if owner is not None and owner not in matched_ids:
            raise pr.CmdError("CONFLICT " + fresh)
        if fresh in seen:
            raise pr.CmdError("CONFLICT " + fresh)
        seen[fresh] = rec["id"]
        plan.append((rec["id"], fresh))
    return plan, start, step


def apply_rename(store, args):
    plan, start, step = plan_rename(store, args)
    for mid, fresh in plan:
        rec = store.find(mid)
        rec["name"] = fresh
    last = -1
    if plan:
        last = start + (len(plan) - 1) * step
    return "OK RENAME %d %d" % (len(plan), last)
