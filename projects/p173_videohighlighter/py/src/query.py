"""Registry listing, score-range filtering and id ordering."""

import parser as px
import store as st


def sorted_ids(store):
    ids = st.clip_ids(store)
    ids.sort()
    return ids


def clip_line(clip):
    return "C %s %d %d %d" % (clip["id"], clip["start"], clip["end"], clip["score"])


def cmd_list(store, tokens):
    if len(tokens) == 1:
        lo = 0
        hi = px.MAX_SCORE
    elif len(tokens) == 3:
        code_l, lo = px.classify_int(tokens[1], 0, px.MAX_SCORE)
        if code_l != "OK":
            return ["ERR " + code_l]
        code_h, hi = px.classify_int(tokens[2], 0, px.MAX_SCORE)
        if code_h != "OK":
            return ["ERR " + code_h]
        if lo > hi:
            return ["ERR RANGE"]
    else:
        return ["ERR ARGS"]
    rows = []
    for cid in sorted_ids(store):
        clip = st.get_clip(store, cid)
        if clip["score"] < lo or clip["score"] > hi:
            continue
        rows.append(clip_line(clip))
    lines = ["LIST %d" % len(rows)]
    for row in rows:
        lines.append(row)
    return lines
