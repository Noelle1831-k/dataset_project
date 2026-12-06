"""State transitions: device enrolment, vulnerability intake, patching, access logs."""

import history
import store
from parser import arg_count, is_class, is_ident, is_verdict, parse_int


def cmd_dev(state, toks):
    if not arg_count(toks, 4):
        return ["ERR ARGS"]
    did, name, cls, crit_tok = toks
    if not is_ident(did) or not is_ident(name):
        return ["ERR ARGS"]
    if not is_class(cls):
        return ["ERR CLASS"]
    crit = parse_int(crit_tok, 1, 5)
    if crit is None:
        return ["ERR ARGS"]
    if store.find_device(state, did) is not None:
        return ["ERR DUP_ID"]
    if not store.add_device(state, did, name, cls, crit):
        return ["ERR LIMIT"]
    history.record(state, "DEV", did, "", 0)
    return ["OK DEV " + did]


def cmd_vuln(state, toks):
    if not arg_count(toks, 4):
        return ["ERR ARGS"]
    did, vid, sev_tok, cvss_tok = toks
    if not is_ident(did) or not is_ident(vid):
        return ["ERR ARGS"]
    sev = parse_int(sev_tok, 1, 5)
    cvss = parse_int(cvss_tok, 0, 10000)
    if sev is None or cvss is None:
        return ["ERR ARGS"]
    if store.find_device(state, did) is None:
        return ["ERR NO_DEVICE"]
    if store.find_vuln(state, vid) is not None:
        return ["ERR DUP_ID"]
    if not store.add_vuln(state, did, vid, sev, cvss):
        return ["ERR LIMIT"]
    history.record(state, "VULN", did, vid, 0)
    opens = store.open_count(state, did)
    return ["OK VULN " + vid + " open=" + str(opens) + " cost=" + str(sev * 10)]


def cmd_patch(state, toks):
    if not arg_count(toks, 1):
        return ["ERR ARGS"]
    vid = toks[0]
    if not is_ident(vid):
        return ["ERR ARGS"]
    vuln = store.find_vuln(state, vid)
    if vuln is None:
        return ["ERR NO_VULN"]
    if vuln["patched"]:
        return ["ERR ALREADY"]
    cost = vuln["sev"] * 10
    if state["budget"] < cost:
        return ["ERR BUDGET"]
    vuln["patched"] = True
    state["budget"] -= cost
    history.record(state, "PATCH", vuln["dev"], vid, cost)
    return ["OK PATCH " + vid + " left=" + str(state["budget"])]


def cmd_access(state, toks):
    if not arg_count(toks, 2):
        return ["ERR ARGS"]
    did, verdict = toks
    if not is_ident(did):
        return ["ERR ARGS"]
    if not is_verdict(verdict):
        return ["ERR VERDICT"]
    if store.find_device(state, did) is None:
        return ["ERR NO_DEVICE"]
    if not store.add_attempt(state, did, verdict):
        return ["ERR LIMIT"]
    history.record(state, "ACCESS", did, "", 0)
    return ["OK ACCESS " + did + " " + verdict]
