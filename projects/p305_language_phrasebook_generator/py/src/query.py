"""Filtered listing and inclusive level range scans."""

from parser import parse_category, parse_int


def select(store, cat, lo, hi):
    chosen = []
    for pid in store.ids_sorted():
        rec = store.get(pid)
        if cat is not None and rec.cat != cat:
            continue
        if rec.level < lo:
            continue
        if rec.level > hi:
            continue
        chosen.append(rec)
    return chosen


def do_list(store, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    cat_tok = args[0]
    cat = None
    if cat_tok != "*":
        cat = parse_category(cat_tok)
        if cat is None:
            return ["ERR CAT"]
    lo = parse_int(args[1])
    if lo is None:
        return ["ERR ARG"]
    hi = parse_int(args[2])
    if hi is None:
        return ["ERR ARG"]
    chosen = select(store, cat, lo, hi)
    out = ["CNT %d" % len(chosen)]
    index = 0
    while index < len(chosen):
        out.append(chosen[index].line())
        index += 1
    return out


def count_in_range(store, lo, hi):
    total = 0
    for pid in store.ids_sorted():
        rec = store.get(pid)
        if rec.level >= lo and rec.level <= hi:
            total += 1
    return total
