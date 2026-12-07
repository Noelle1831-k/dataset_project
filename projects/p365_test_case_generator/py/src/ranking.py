"""Deterministic multi-key ordering (weight desc, numeric id asc)."""
from parser import parse_int, kind_name


def id_num(cid):
    if not cid or cid[0] != "C":
        return 0
    val = 0
    for ch in cid[1:]:
        if not ("0" <= ch <= "9"):
            return 0
        val = val * 10 + int(ch)
    return val


def less(a, b):
    if a.weight != b.weight:
        return a.weight > b.weight
    return id_num(a.cid) < id_num(b.cid)


def sort_cases(cases, kind_filter, min_weight):
    picked = []
    for c in cases:
        if kind_filter >= 0 and c.kind != kind_filter:
            continue
        if c.weight < min_weight:
            continue
        picked.append(c)
    for i in range(1, len(picked)):
        key = picked[i]
        j = i - 1
        while j >= 0 and less(key, picked[j]):
            picked[j + 1] = picked[j]
            j -= 1
        picked[j + 1] = key
    return picked


def format_case(c):
    parts = " ".join(str(v) for v in c.args)
    return "CASE " + c.cid + " " + kind_name(c.kind) + " " + str(c.weight) + " " + parts + " => " + str(c.expected)


def op_top(store, tok):
    if len(tok) != 3:
        return "ERR ARG"
    suite = store.find(tok[0])
    if suite is None:
        return "ERR SUITE"
    k = parse_int(tok[2])
    if k is None:
        return "ERR ARG"
    if k < 1 or k > 10000:
        return "ERR ARG"
    rows = sort_cases(suite.cases, -1, 0)
    shown = 0
    lines = []
    for c in rows:
        if shown >= k:
            break
        shown += 1
        lines.append("RANK " + str(shown) + " " + c.cid + " " + kind_name(c.kind) + " " + str(c.weight))
    lines.append("END TOP " + str(shown))
    return "\n".join(lines)
