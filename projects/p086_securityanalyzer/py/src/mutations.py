"""Create/update state transitions with validation and invariant checks."""

from parser import is_id, parse_bounded
from store import Asset, Vuln


def cmd_asset(store, hist, args):
    if len(args) != 3:
        return "ERR SYNTAX"
    aid = args[0]
    name = args[1]
    if not is_id(aid) or not is_id(name):
        return "ERR ARG"
    tier = parse_bounded(args[2], 1, 5)
    if tier is None:
        return "ERR ARG"
    if store.asset(aid) is not None:
        return "ERR EXISTS"
    store.add_asset(Asset(aid, name, tier))
    hist.push("ASSET", aid)
    return "OK ASSET " + aid


def cmd_vuln(store, hist, args):
    if len(args) != 4:
        return "ERR SYNTAX"
    vid = args[0]
    aid = args[1]
    if not is_id(vid) or not is_id(aid):
        return "ERR ARG"
    severity = parse_bounded(args[2], 1, 4)
    if severity is None:
        return "ERR ARG"
    score_bp = parse_bounded(args[3], 0, 10000)
    if score_bp is None:
        return "ERR ARG"
    if store.vuln(vid) is not None:
        return "ERR EXISTS"
    if store.asset(aid) is None:
        return "ERR NOT_FOUND"
    store.add_vuln(Vuln(vid, aid, severity, score_bp))
    hist.push("VULN", vid)
    return "OK VULN " + vid


def cmd_patch(store, hist, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    vid = args[0]
    if not is_id(vid):
        return "ERR ARG"
    vuln = store.vuln(vid)
    if vuln is None:
        return "ERR NOT_FOUND"
    if vuln.patched == 1:
        return "ERR ALREADY_PATCHED"
    vuln.patched = 1
    hist.push("PATCH", vid)
    return "OK PATCH " + vid
