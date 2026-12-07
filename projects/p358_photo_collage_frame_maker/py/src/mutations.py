"""State transitions: canvas, images, frames, placements and undo."""

import history as history_mod
import parser
import store


def ok():
    return "OK"


def fail(code):
    return "ERR " + code


def fits(state, x, y, w, h):
    if x < 0 or y < 0:
        return False
    if w < 1 or h < 1:
        return False
    if x + w > state.canvas_w:
        return False
    if y + h > state.canvas_h:
        return False
    return True


def cmd_canvas(state, hist, args):
    vals = parser.int_args(args, 2)
    if vals is None:
        return fail("E_ARGS")
    w, h = vals
    if w < 1 or w > 4096 or h < 1 or h > 4096:
        return fail("E_RANGE")
    hist.push(state)
    state.canvas_w = w
    state.canvas_h = h
    state.places = {}
    return ok()


def cmd_image(state, hist, args):
    vals = parser.int_args(args, 3)
    if vals is None:
        return fail("E_ARGS")
    iid, w, h = vals
    if iid < 1 or iid > store.MAX_ID or w < 1 or w > 2048 or h < 1 or h > 2048:
        return fail("E_RANGE")
    if iid in state.images:
        return fail("E_DUP")
    if len(state.images) >= store.MAX_IMAGES:
        return fail("E_LIMIT")
    hist.push(state)
    state.images[iid] = store.Image(w, h)
    return ok()


def cmd_frame(state, hist, args):
    vals = parser.int_args(args, 2)
    if vals is None:
        return fail("E_ARGS")
    fid, border = vals
    if fid < 1 or fid > store.MAX_ID or border < 0 or border > 64:
        return fail("E_RANGE")
    if fid in state.frames:
        return fail("E_DUP")
    if len(state.frames) >= store.MAX_FRAMES:
        return fail("E_LIMIT")
    hist.push(state)
    state.frames[fid] = store.Frame(border)
    return ok()


def cmd_place(state, hist, args):
    vals = parser.int_args(args, 7)
    if vals is None:
        return fail("E_ARGS")
    pid, iid, fid, x, y, w, h = vals
    if pid < 1 or pid > store.MAX_ID or iid < 1 or iid > store.MAX_ID:
        return fail("E_RANGE")
    if fid < 1 or fid > store.MAX_ID or w < 1 or w > 2048 or h < 1 or h > 2048:
        return fail("E_RANGE")
    if not state.has_canvas():
        return fail("E_NO_CANVAS")
    if iid not in state.images:
        return fail("E_NO_IMAGE")
    if fid not in state.frames:
        return fail("E_NO_FRAME")
    if pid in state.places:
        return fail("E_DUP")
    if len(state.places) >= store.MAX_PLACEMENTS:
        return fail("E_LIMIT")
    if not fits(state, x, y, w, h):
        return fail("E_RANGE")
    hist.push(state)
    state.places[pid] = store.Placement(pid, iid, fid, x, y, w, h)
    return ok()


def cmd_geom(state, hist, args):
    vals = parser.int_args(args, 5)
    if vals is None:
        return fail("E_ARGS")
    pid, x, y, w, h = vals
    if pid < 1 or pid > store.MAX_ID or w < 1 or w > 2048 or h < 1 or h > 2048:
        return fail("E_RANGE")
    if not state.has_canvas():
        return fail("E_NO_CANVAS")
    place = state.places.get(pid)
    if place is None:
        return fail("E_NO_PLACEMENT")
    if not fits(state, x, y, w, h):
        return fail("E_RANGE")
    hist.push(state)
    place.x = x
    place.y = y
    place.w = w
    place.h = h
    return ok()


def cmd_drop(state, hist, args):
    vals = parser.int_args(args, 1)
    if vals is None:
        return fail("E_ARGS")
    pid = vals[0]
    if pid < 1 or pid > store.MAX_ID:
        return fail("E_RANGE")
    if pid not in state.places:
        return fail("E_NO_PLACEMENT")
    hist.push(state)
    del state.places[pid]
    return ok()


def cmd_undo(state, hist, args):
    if len(args) != 0:
        return fail("E_ARGS")
    snap = hist.last()
    if snap is None:
        return fail("E_NO_UNDO")
    hist.pop()
    state.restore(snap)
    return ok()
