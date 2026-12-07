import parser
import store as st
import analytics


def handle_add(data, hist, toks):
    if len(toks) != 6:
        return "ERR ARGS"
    code, rid = parser.parse_id(toks[1])
    if code is not None:
        return "ERR " + code
    code, mode = parser.parse_mode(toks[2])
    if code is not None:
        return "ERR " + code
    code, dist = parser.parse_int(toks[3], 1, 200000)
    if code is not None:
        return "ERR " + code
    code, start = parser.parse_int(toks[4], 0, 1439)
    if code is not None:
        return "ERR " + code
    code, traffic = parser.parse_int(toks[5], 0, 100)
    if code is not None:
        return "ERR " + code
    if data.has(rid):
        return "ERR DUP"
    dur = analytics.estimate(mode, dist, start, traffic)
    rec = st.make_record(rid, mode, dist, start, traffic, dur)
    if not data.insert(rec):
        return "ERR STATE"
    hist.record_add(rid)
    return "OK %s %d" % (rid, dur)


def handle_upd(data, hist, toks):
    if len(toks) != 4:
        return "ERR ARGS"
    code, rid = parser.parse_id(toks[1])
    if code is not None:
        return "ERR " + code
    code, dist = parser.parse_int(toks[2], 1, 200000)
    if code is not None:
        return "ERR " + code
    code, traffic = parser.parse_int(toks[3], 0, 100)
    if code is not None:
        return "ERR " + code
    rec = data.get(rid)
    if rec is None:
        return "ERR NOENT"
    prev = st.snapshot(rec)
    rec["dist"] = dist
    rec["traffic"] = traffic
    rec["dur"] = analytics.estimate(rec["mode"], dist, rec["start"], traffic)
    rec["actual"] = None
    hist.record_update(prev)
    return "OK %s %d" % (rid, rec["dur"])


def handle_del(data, hist, toks):
    if len(toks) != 2:
        return "ERR ARGS"
    code, rid = parser.parse_id(toks[1])
    if code is not None:
        return "ERR " + code
    rec = data.get(rid)
    if rec is None:
        return "ERR NOENT"
    hist.record_delete(st.snapshot(rec))
    data.remove(rid)
    return "OK " + rid


def handle_done(data, hist, toks):
    if len(toks) != 3:
        return "ERR ARGS"
    code, rid = parser.parse_id(toks[1])
    if code is not None:
        return "ERR " + code
    code, actual = parser.parse_int(toks[2], 0, 100000)
    if code is not None:
        return "ERR " + code
    rec = data.get(rid)
    if rec is None:
        return "ERR NOENT"
    prev = rec["actual"]
    rec["actual"] = actual
    hist.record_done(rid, prev)
    return "OK %s %d" % (rid, actual - rec["dur"])
