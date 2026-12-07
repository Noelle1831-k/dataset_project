"""State transitions for suites and cases, including validation and undo records."""

import history
from parser import parse_uint, valid_id
from store import Case


def cmd_suite(st, hist, toks):
    if len(toks) != 3:
        return ["ERR ARG"]
    sid = toks[1]
    if not valid_id(sid):
        return ["ERR ARG"]
    budget = parse_uint(toks[2])
    if budget is None:
        return ["ERR ARG"]
    if budget < 0 or budget > 1000000:
        return ["ERR RANGE"]
    failure = st.add_suite(sid, budget)
    if failure is not None:
        return ["ERR " + failure]
    history.push(hist, {"op": "SUITE", "sid": sid})
    return ["OK SUITE " + sid]


def cmd_case(st, hist, toks):
    if len(toks) != 5:
        return ["ERR ARG"]
    cid = toks[1]
    sid = toks[2]
    if not valid_id(cid) or not valid_id(sid):
        return ["ERR ARG"]
    priority = parse_uint(toks[3])
    duration = parse_uint(toks[4])
    if priority is None or duration is None:
        return ["ERR ARG"]
    if priority < 1 or priority > 5:
        return ["ERR RANGE"]
    if duration < 1 or duration > 100000:
        return ["ERR RANGE"]
    if not st.has_suite(sid):
        return ["ERR NO_SUITE"]
    holder = Case(cid, sid, priority, duration)
    failure = st.add_case(holder)
    if failure is not None:
        return ["ERR " + failure]
    history.push(hist, {"op": "CASE", "case": holder.clone()})
    return ["OK CASE " + cid]


def cmd_update(st, hist, toks):
    if len(toks) != 4:
        return ["ERR ARG"]
    cid = toks[1]
    if not valid_id(cid):
        return ["ERR ARG"]
    priority = parse_uint(toks[2])
    duration = parse_uint(toks[3])
    if priority is None or duration is None:
        return ["ERR ARG"]
    if priority < 1 or priority > 5:
        return ["ERR RANGE"]
    if duration < 1 or duration > 100000:
        return ["ERR RANGE"]
    if cid not in st.cases:
        return ["ERR NO_CASE"]
    holder = st.cases[cid]
    history.push(hist, {"op": "UPDATE", "case": holder.clone()})
    holder.priority = priority
    holder.duration = duration
    return ["OK UPDATE " + cid]


def cmd_del(st, hist, toks):
    if len(toks) != 2:
        return ["ERR ARG"]
    cid = toks[1]
    if not valid_id(cid):
        return ["ERR ARG"]
    holder = st.cases.get(cid)
    if holder is None:
        return ["ERR NO_CASE"]
    history.push(hist, {"op": "DEL", "case": holder.clone()})
    del st.cases[cid]
    return ["OK DEL " + cid]
