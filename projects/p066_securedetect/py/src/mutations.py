"""State transitions for alerts: create, update, mitigate and delete."""

from parser import (parse_int, score_in_range, severity_in_range,
                    STATUS_ACTIVE, valid_id, valid_type)
from store import Alert


def apply_add(store, history, args):
    if len(args) != 5:
        return ["ERR SYNTAX"]
    aid, atype, sev_tok, src, score_tok = args
    if not valid_id(aid):
        return ["ERR ID"]
    if not valid_type(atype):
        return ["ERR TYPE"]
    sev = parse_int(sev_tok)
    if sev is None:
        return ["ERR ARG"]
    score = parse_int(score_tok)
    if score is None:
        return ["ERR ARG"]
    if not severity_in_range(sev) or not score_in_range(score):
        return ["ERR RANGE"]
    if store.contains(aid):
        return ["ERR EXISTS"]
    if store.is_full():
        return ["ERR CAPACITY"]
    alert = Alert(aid, atype, sev, src, score, STATUS_ACTIVE)
    store.put(alert)
    history.record("ADD", aid, None)
    return ["OK ADD " + aid]


def apply_update(store, history, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    aid = args[0]
    if not valid_id(aid):
        return ["ERR ID"]
    if not store.contains(aid):
        return ["ERR MISSING"]
    sev = parse_int(args[1])
    score = parse_int(args[2])
    if sev is None or score is None:
        return ["ERR ARG"]
    if not severity_in_range(sev) or not score_in_range(score):
        return ["ERR RANGE"]
    alert = store.get(aid)
    previous = (alert.severity, alert.score)
    alert.severity = sev
    alert.score = score
    history.record("UPDATE", aid, previous)
    return ["OK UPDATE " + aid]


def apply_mitigate(store, history, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    aid = args[0]
    if not valid_id(aid):
        return ["ERR ID"]
    if not store.contains(aid):
        return ["ERR MISSING"]
    alert = store.get(aid)
    if alert.status != STATUS_ACTIVE:
        return ["ERR ALREADY"]
    alert.status = "MITIGATED"
    history.record("MITIGATE", aid, None)
    return ["OK MITIGATE " + aid]


def apply_delete(store, history, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    aid = args[0]
    if not valid_id(aid):
        return ["ERR ID"]
    if not store.contains(aid):
        return ["ERR MISSING"]
    removed = store.remove(aid)
    history.record("DEL", aid, removed)
    return ["OK DEL " + aid]
