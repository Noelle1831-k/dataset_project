"""Create, update and delete state transitions with invariant checks."""

import history
import parser as px
import store as st


def err(code):
    return "ERR " + code


def cmd_config(store, hist, tokens):
    if len(tokens) != 4:
        return [err("ARGS")]
    code_t, target = px.classify_int(tokens[1], 1, px.MAX_MS)
    if code_t != "OK":
        return [err(code_t)]
    code_m, maxc = px.classify_int(tokens[2], 1, px.MAX_CLIPS_LIMIT)
    if code_m != "OK":
        return [err(code_m)]
    code_s, mins = px.classify_int(tokens[3], 0, px.MAX_SCORE)
    if code_s != "OK":
        return [err(code_s)]
    history.push(store, hist)
    st.set_config(store, target, maxc, mins)
    return ["OK CONFIG %d %d %d" % (target, maxc, mins)]


def cmd_add(store, hist, tokens):
    if len(tokens) != 5:
        return [err("ARGS")]
    cid = tokens[1]
    if not px.valid_id(cid):
        return [err("ID")]
    code_s, start = px.classify_int(tokens[2], 0, px.MAX_MS)
    if code_s != "OK":
        return [err(code_s)]
    code_e, end = px.classify_int(tokens[3], 1, px.MAX_MS)
    if code_e != "OK":
        return [err(code_e)]
    if end <= start:
        return [err("RANGE")]
    code_v, score = px.classify_int(tokens[4], 0, px.MAX_SCORE)
    if code_v != "OK":
        return [err(code_v)]
    if st.has_clip(store, cid):
        return [err("DUPLICATE")]
    if st.clip_count(store) >= st.CAPACITY:
        return [err("CAP")]
    history.push(store, hist)
    st.put_clip(store, {"id": cid, "start": start, "end": end, "score": score})
    return ["OK ADD %s %d" % (cid, st.clip_count(store))]


def cmd_update(store, hist, tokens):
    if len(tokens) != 3:
        return [err("ARGS")]
    cid = tokens[1]
    if not px.valid_id(cid):
        return [err("ID")]
    code_v, score = px.classify_int(tokens[2], 0, px.MAX_SCORE)
    if code_v != "OK":
        return [err(code_v)]
    if not st.has_clip(store, cid):
        return [err("NOTFOUND")]
    history.push(store, hist)
    st.get_clip(store, cid)["score"] = score
    return ["OK UPDATE %s %d %d" % (cid, score, st.clip_count(store))]


def cmd_del(store, hist, tokens):
    if len(tokens) != 2:
        return [err("ARGS")]
    cid = tokens[1]
    if not px.valid_id(cid):
        return [err("ID")]
    if not st.has_clip(store, cid):
        return [err("NOTFOUND")]
    history.push(store, hist)
    st.drop_clip(store, cid)
    return ["OK DEL %s %d" % (cid, st.clip_count(store))]
