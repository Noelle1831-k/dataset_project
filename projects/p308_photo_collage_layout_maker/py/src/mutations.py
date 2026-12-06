"""State transitions for canvas setup, photo creation, movement and styling."""

import history
import parser as P
import store


def canvas(state, toks):
    if not P.argc_is(toks, (3,)):
        return ["ERR E_SYNTAX"]
    cw = P.to_int(toks[1])
    ch = P.to_int(toks[2])
    if cw is None or ch is None:
        return ["ERR E_ARG"]
    if not P.in_range(cw, 1, store.MAX_W) or not P.in_range(ch, 1, store.MAX_H):
        return ["ERR E_ARG"]
    store.reset_state(state, cw, ch)
    return ["OK CANVAS %d %d" % (cw, ch)]


def add_photo(state, toks):
    if not P.argc_is(toks, (4, 6)):
        return ["ERR E_SYNTAX"]
    pid = toks[1]
    if not P.valid_id(pid):
        return ["ERR E_ID"]
    if not state["ready"]:
        return ["ERR E_STATE"]
    w = P.to_int(toks[2])
    h = P.to_int(toks[3])
    if w is None or h is None:
        return ["ERR E_ARG"]
    if w < 1 or h < 1:
        return ["ERR E_ARG"]
    if w > state["cw"] or h > state["ch"]:
        return ["ERR E_BOUNDS"]
    if store.item_count(state) >= store.MAX_PHOTOS:
        return ["ERR E_LIMIT"]
    if store.find_index(state, pid) >= 0:
        return ["ERR E_DUP"]
    if len(toks) == 6:
        x = P.to_int(toks[4])
        y = P.to_int(toks[5])
        if x is None or y is None:
            return ["ERR E_ARG"]
        if x < 0 or y < 0 or x + w > state["cw"] or y + h > state["ch"]:
            return ["ERR E_BOUNDS"]
        if store.overlaps(state, x, y, w, h, None):
            return ["ERR E_OVERLAP"]
    else:
        spot = store.fit_position(state, w, h)
        if spot is None:
            return ["ERR E_FIT"]
        x = spot[0]
        y = spot[1]
    history.push(state)
    store.append_item(state, store.make_item(pid, x, y, w, h))
    return ["OK ADD %s %d %d" % (pid, x, y)]


def move_photo(state, toks):
    if not P.argc_is(toks, (4, 6)):
        return ["ERR E_SYNTAX"]
    pid = toks[1]
    if not P.valid_id(pid):
        return ["ERR E_ID"]
    if not state["ready"]:
        return ["ERR E_STATE"]
    idx = store.find_index(state, pid)
    if idx < 0:
        return ["ERR E_MISSING"]
    item = state["items"][idx]
    x = P.to_int(toks[2])
    y = P.to_int(toks[3])
    if x is None or y is None:
        return ["ERR E_ARG"]
    w = item["w"]
    h = item["h"]
    if len(toks) == 6:
        nw = P.to_int(toks[4])
        nh = P.to_int(toks[5])
        if nw is None or nh is None:
            return ["ERR E_ARG"]
        if nw < 1 or nh < 1:
            return ["ERR E_ARG"]
        w = nw
        h = nh
    if x < 0 or y < 0 or x + w > state["cw"] or y + h > state["ch"]:
        return ["ERR E_BOUNDS"]
    if store.overlaps(state, x, y, w, h, pid):
        return ["ERR E_OVERLAP"]
    history.push(state)
    item["x"] = x
    item["y"] = y
    item["w"] = w
    item["h"] = h
    return ["OK MOVE %s %d %d %d %d" % (pid, x, y, w, h)]


def style_photo(state, toks):
    if not P.argc_is(toks, (4,)):
        return ["ERR E_SYNTAX"]
    pid = toks[1]
    if not P.valid_id(pid):
        return ["ERR E_ID"]
    if not state["ready"]:
        return ["ERR E_STATE"]
    border = P.to_int(toks[2])
    effect = P.to_int(toks[3])
    if border is None or effect is None:
        return ["ERR E_ARG"]
    if not P.in_range(border, 0, store.MAX_BORDER):
        return ["ERR E_ARG"]
    if not P.in_range(effect, 0, store.MAX_EFFECT):
        return ["ERR E_ARG"]
    idx = store.find_index(state, pid)
    if idx < 0:
        return ["ERR E_MISSING"]
    history.push(state)
    item = state["items"][idx]
    item["border"] = border
    item["effect"] = effect
    return ["OK STYLE %s %d %d" % (pid, border, effect)]


def remove_photo(state, toks):
    if not P.argc_is(toks, (2,)):
        return ["ERR E_SYNTAX"]
    pid = toks[1]
    if not P.valid_id(pid):
        return ["ERR E_ID"]
    if not state["ready"]:
        return ["ERR E_STATE"]
    idx = store.find_index(state, pid)
    if idx < 0:
        return ["ERR E_MISSING"]
    history.push(state)
    store.remove_at(state, idx)
    return ["OK REMOVE %s" % pid]


HANDLERS = {
    "CANVAS": canvas,
    "ADD": add_photo,
    "MOVE": move_photo,
    "STYLE": style_photo,
    "REMOVE": remove_photo,
}


def apply(state, cmd, toks):
    handler = HANDLERS.get(cmd)
    if handler is None:
        return None
    return handler(state, toks)
