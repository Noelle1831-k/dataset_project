"""State transitions for create, add, replace, delete and octave ranges."""

import store
from parser import failure


def create_scale(state, hist, req):
    if not req.arity(5):
        return failure(req)
    sid = req.ident(1)
    root = req.ranged(2, 0, 11)
    lo = req.ranged(3, 0, 8)
    hi = req.ranged(4, 0, 8)
    if req.error:
        return failure(req)
    if lo > hi:
        return "ERR DOMAIN"
    if state.find(sid) is not None:
        return "ERR DUP_ID"
    if state.is_full():
        return "ERR FULL"
    hist.push(state)
    state.insert(store.Scale(sid, root, lo, hi))
    return "OK CREATED " + sid


def add_degree(state, hist, req):
    if not req.arity(3):
        return failure(req)
    sid = req.ident(1)
    semitone = req.ranged(2, 0, 11)
    if req.error:
        return failure(req)
    scale = state.find(sid)
    if scale is None:
        return "ERR NOENT"
    if scale.count() >= store.MAX_DEGREES:
        return "ERR FULL"
    if semitone in scale.degrees:
        return "ERR DUP_DEGREE"
    hist.push(state)
    scale.add_degree(semitone)
    return "OK ADDED %s %d" % (sid, scale.count())


def set_degree(state, hist, req):
    if not req.arity(4):
        return failure(req)
    sid = req.ident(1)
    index = req.integer(2)
    semitone = req.ranged(3, 0, 11)
    if req.error:
        return failure(req)
    scale = state.find(sid)
    if scale is None:
        return "ERR NOENT"
    if index < 1 or index > scale.count():
        return "ERR NOENT"
    if semitone in scale.degrees and scale.degrees[index - 1] != semitone:
        return "ERR DUP_DEGREE"
    hist.push(state)
    scale.replace_degree(index - 1, semitone)
    return "OK SET %s %d" % (sid, scale.count())


def delete_degree(state, hist, req):
    if not req.arity(3):
        return failure(req)
    sid = req.ident(1)
    index = req.integer(2)
    if req.error:
        return failure(req)
    scale = state.find(sid)
    if scale is None:
        return "ERR NOENT"
    if index < 1 or index > scale.count():
        return "ERR NOENT"
    hist.push(state)
    scale.remove_degree(index - 1)
    return "OK DELETED %s %d" % (sid, scale.count())


def set_range(state, hist, req):
    if not req.arity(4):
        return failure(req)
    sid = req.ident(1)
    lo = req.ranged(2, 0, 8)
    hi = req.ranged(3, 0, 8)
    if req.error:
        return failure(req)
    if lo > hi:
        return "ERR DOMAIN"
    scale = state.find(sid)
    if scale is None:
        return "ERR NOENT"
    hist.push(state)
    scale.lo = lo
    scale.hi = hi
    return "OK RANGE %s %d %d" % (sid, lo, hi)
