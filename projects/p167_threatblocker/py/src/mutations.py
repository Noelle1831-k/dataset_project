"""State transitions: rule insertion, update and deletion with validation."""

from store import Rule, CAPACITY
from parser import parse_positive, parse_name, parse_uint, in_range


def add_rule(store, args):
    if len(args) != 5:
        return "ERR ARGS"
    rid = parse_positive(args[0])
    if rid is None:
        return "ERR BAD_ID"
    name = parse_name(args[1])
    if name is None:
        return "ERR BAD_NAME"
    sev = in_range(args[2], 1, 100)
    if sev is None:
        return "ERR BAD_SEV"
    cat = in_range(args[3], 1, 5)
    if cat is None:
        return "ERR BAD_CAT"
    hits = parse_uint(args[4])
    if hits is None:
        return "ERR BAD_HITS"
    if store.get(rid) is not None:
        return "ERR DUP_ID"
    if store.size() >= CAPACITY:
        return "ERR FULL"
    store.snapshot()
    store.rules[rid] = Rule(rid, name, sev, cat, hits)
    return "OK ADD %d" % rid


def update_rule(store, args):
    if len(args) != 4:
        return "ERR ARGS"
    rid = parse_positive(args[0])
    if rid is None:
        return "ERR BAD_ID"
    sev = in_range(args[1], 1, 100)
    if sev is None:
        return "ERR BAD_SEV"
    cat = in_range(args[2], 1, 5)
    if cat is None:
        return "ERR BAD_CAT"
    hits = parse_uint(args[3])
    if hits is None:
        return "ERR BAD_HITS"
    rule = store.get(rid)
    if rule is None:
        return "ERR NO_ID"
    store.snapshot()
    rule.sev = sev
    rule.cat = cat
    rule.hits = hits
    return "OK UPD %d" % rid


def delete_rule(store, args):
    if len(args) != 1:
        return "ERR ARGS"
    rid = parse_positive(args[0])
    if rid is None:
        return "ERR BAD_ID"
    if store.get(rid) is None:
        return "ERR NO_ID"
    store.snapshot()
    del store.rules[rid]
    return "OK DEL %d" % rid


def toggle_rule(store, args):
    if len(args) != 2:
        return "ERR ARGS"
    rid = parse_positive(args[0])
    if rid is None:
        return "ERR BAD_ID"
    flag = in_range(args[1], 0, 1)
    if flag is None:
        return "ERR BAD_FLAG"
    rule = store.get(rid)
    if rule is None:
        return "ERR NO_ID"
    store.snapshot()
    rule.en = flag
    return "OK TOG %d %d" % (rid, flag)
