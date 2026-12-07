"""Atomic state transitions: suite creation, case CRUD, batch generation."""
from parser import parse_int, parse_kind, parse_vector, parse_range, valid_name
from store import MAX_CASES, MAX_WEIGHT, MAX_ARITY, Case, Suite, expect_of

MAX_GEN = 12


def op_suite(store, tok):
    if len(tok) != 4:
        return "ERR ARG"
    name = tok[0]
    if not valid_name(name):
        return "ERR ARG"
    arity = parse_int(tok[1])
    if arity is None or arity < 1 or arity > MAX_ARITY:
        return "ERR ARG"
    rng = parse_range(tok[2], tok[3])
    if rng is None:
        return "ERR ARG"
    if store.find(name) is not None:
        return "ERR DUP"
    suite = Suite(name, arity, rng[0], rng[1])
    if not store.put(suite):
        return "ERR CAP"
    return "OK SUITE " + name + " " + str(arity) + " " + str(rng[0]) + " " + str(rng[1])


def read_weight(tok):
    w = parse_int(tok)
    if w is None or w < 1 or w > MAX_WEIGHT:
        return -1
    return w


def op_add(store, tok):
    if len(tok) < 3:
        return "ERR ARG"
    suite = store.find(tok[0])
    if suite is None:
        return "ERR SUITE"
    kind = parse_kind(tok[1])
    if kind < 0:
        return "ERR KIND"
    weight = read_weight(tok[2])
    if weight < 0:
        return "ERR WEIGHT"
    args = parse_vector(tok[3:], suite.arity)
    if args is None:
        return "ERR ARG"
    if len(suite.cases) >= MAX_CASES:
        return "ERR CAP"
    cid = suite.new_cid()
    suite.cases.append(Case(cid, kind, weight, args))
    suite.next_id += 1
    return "OK ADD " + cid


def op_upd(store, tok):
    if len(tok) < 3:
        return "ERR ARG"
    suite = store.find(tok[0])
    if suite is None:
        return "ERR SUITE"
    case = suite.find(tok[1])
    if case is None:
        return "ERR ID"
    kind = parse_kind(tok[2])
    if kind < 0:
        return "ERR KIND"
    if len(tok) < 4:
        return "ERR ARG"
    weight = read_weight(tok[3])
    if weight < 0:
        return "ERR WEIGHT"
    args = parse_vector(tok[4:], suite.arity)
    if args is None:
        return "ERR ARG"
    case.kind = kind
    case.weight = weight
    case.args = args
    case.expected = expect_of(args)
    return "OK UPD " + case.cid


def op_del(store, tok):
    if len(tok) != 2:
        return "ERR ARG"
    suite = store.find(tok[0])
    if suite is None:
        return "ERR SUITE"
    cid = tok[1]
    idx = -1
    for i in range(len(suite.cases)):
        if suite.cases[i].cid == cid:
            idx = i
            break
    if idx < 0:
        return "ERR ID"
    suite.cases.pop(idx)
    return "OK DEL " + cid


def gen_point(suite, i, j):
    lo = suite.lo
    hi = suite.hi
    mid = (lo + hi) // 2
    up = (lo + hi + 1) // 2
    spread = hi - lo
    step = spread // 7
    if step < 1:
        step = 1
    base = [lo, hi, 0, mid, up, lo + step, hi - step, -step]
    v = base[(i * 3 + j * 5 + spread) % 8]
    v += (i % 3) - 1
    if v < lo:
        v = lo
    if v > hi:
        v = hi
    return v


def op_gen(store, tok):
    if len(tok) != 3:
        return "ERR ARG"
    suite = store.find(tok[0])
    if suite is None:
        return "ERR SUITE"
    kind = parse_kind(tok[1])
    if kind < 0:
        return "ERR KIND"
    count = parse_int(tok[2])
    if count is None or count < 1 or count > MAX_GEN:
        return "ERR ARG"
    if len(suite.cases) + count > MAX_CASES:
        return "ERR CAP"
    for i in range(count):
        args = []
        for j in range(suite.arity):
            args.append(gen_point(suite, i, j))
        weight = 1000 + (i * 375) % 4000
        cid = suite.new_cid()
        suite.cases.append(Case(cid, kind, weight, args))
        suite.next_id += 1
    return "OK GEN " + str(count)
