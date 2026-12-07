"""State transitions for characters and party formation."""

from analytics import evaluate_party
from parser import parse_add, parse_set, parse_maxsize, valid_class, parse_int, in_range
from ranking import build_party
from store import make_character


def add_character(store, history, tokens):
    parsed = parse_add(tokens)
    if parsed is None:
        return ["ERR ARGS"]
    cid, name, cls, power, synergy = parsed
    if not valid_class(cls):
        return ["ERR CLASS"]
    if store.find(cid) >= 0:
        return ["ERR DUP"]
    history.push(store)
    store.insert(make_character(cid, name, cls, power, synergy))
    return ["ADD OK %d" % cid]


def delete_character(store, history, tokens):
    if len(tokens) != 2:
        return ["ERR ARGS"]
    cid = parse_int(tokens[1])
    if not in_range(cid, 1, 9999):
        return ["ERR ARGS"]
    if store.find(cid) < 0:
        return ["ERR NOENT"]
    history.push(store)
    store.remove(cid)
    return ["DEL OK %d" % cid]


def update_character(store, history, tokens):
    parsed = parse_set(tokens)
    if parsed is None:
        return ["ERR ARGS"]
    cid, power, synergy = parsed
    if store.find(cid) < 0:
        return ["ERR NOENT"]
    history.push(store)
    ch = store.get(cid)
    ch["power"] = power
    ch["synergy"] = synergy
    return ["SET OK %d" % cid]


def form_party(store, history, tokens):
    if len(tokens) != 2:
        return ["ERR ARGS"]
    maxsize = parse_maxsize(tokens)
    if not in_range(maxsize, 1, 8):
        return ["ERR RANGE"]
    history.push(store)
    score, ids = build_party(store.roster, maxsize)
    store.party = ids
    line = "FORM %d %d" % (score, len(ids))
    if ids:
        line += " " + " ".join(str(cid) for cid in ids)
    return [line]


def eval_party(store):
    score, base, pair, bonus = evaluate_party(store.roster, store.party_sorted())
    return ["EVAL %d %d %d %d %d" % (score, base, pair, bonus, len(store.party))]


def undo_action(store, history, tokens):
    if len(tokens) != 1:
        return ["ERR ARGS"]
    if not history.undo(store):
        return ["UNDO EMPTY"]
    return ["UNDO OK"]
