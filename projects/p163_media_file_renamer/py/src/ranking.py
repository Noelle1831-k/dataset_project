"""Deterministic multi-key ranking with ascending id tie-breaks."""

import parser as pr

DESC_KEYS = ("size", "dur")
KEYS = ("size", "dur", "date", "name")


def rank_key(rec, key):
    if key in DESC_KEYS:
        return (-rec[key], rec["id"])
    return (rec[key], rec["id"])


def ordered(store, key):
    pool = store.sorted_items()
    return sorted(pool, key=lambda rec: rank_key(rec, key))


def rank(store, args):
    pr.arity(args, 2)
    want = pr.parse_int(args[0])
    if want is None:
        raise pr.CmdError("ARG")
    if want < 1 or want > 100:
        raise pr.CmdError("RANGE")
    key = args[1]
    if key not in KEYS:
        raise pr.CmdError("KEY")
    pool = ordered(store, key)
    take = want if want < len(pool) else len(pool)
    lines = ["OK RANK %d" % take]
    for pos in range(take):
        rec = pool[pos]
        lines.append("R %d %s %s %s" % (pos + 1, rec["id"], rec["name"], rec[key]))
    return lines
