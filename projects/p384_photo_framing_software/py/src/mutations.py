"""State transitions for canvas and frame creation/modification/deletion."""
import parser as P
import store as S


def cmd_create(st, tokens):
    if not P.arity(tokens, 4):
        return ("ERR ARG", False)
    width, ok1 = P.parse_int(tokens[1])
    height, ok2 = P.parse_int(tokens[2])
    if not ok1 or not ok2:
        return ("ERR ARG", False)
    if not P.in_range(width, 1, 100000) or not P.in_range(height, 1, 100000):
        return ("ERR ARG", False)
    if not P.is_name(tokens[3], 16):
        return ("ERR BG", False)
    st.reset_canvas(width, height, tokens[3])
    return ("OK CANVAS %d %d %s 0" % (width, height, tokens[3]), True)


def cmd_frame(st, tokens):
    if not st.has_canvas:
        return ("ERR NO_CANVAS", False)
    if not P.arity(tokens, 8):
        return ("ERR ARG", False)
    if not P.in_set(tokens[1], P.STYLES):
        return ("ERR STYLE", False)
    x, okx = P.parse_int(tokens[2])
    y, oky = P.parse_int(tokens[3])
    w, okw = P.parse_int(tokens[4])
    h, okh = P.parse_int(tokens[5])
    border, okb = P.parse_int(tokens[6])
    if not okx or not oky or not okw or not okh or not okb:
        return ("ERR ARG", False)
    if not P.in_set(tokens[7], P.EFFECTS):
        return ("ERR EFFECT", False)
    if not P.in_range(w, 1, 100000) or not P.in_range(h, 1, 100000):
        return ("ERR ARG", False)
    if not P.in_range(border, 0, 1000):
        return ("ERR ARG", False)
    if not P.in_range(x, -100000, 100000) or not P.in_range(y, -100000, 100000):
        return ("ERR ARG", False)
    if not st.fits(x, y, w, h):
        return ("ERR BOUNDS", False)
    frame = st.insert(tokens[1], x, y, w, h, border, tokens[7])
    st.history.append(("frame", frame.id, None, None))
    return ("OK FRAME %d" % frame.id, True)


def cmd_move(st, tokens):
    if not P.arity(tokens, 4):
        return ("ERR ARG", False)
    fid, ok1 = P.parse_int(tokens[1])
    dx, ok2 = P.parse_int(tokens[2])
    dy, ok3 = P.parse_int(tokens[3])
    if not ok1 or not ok2 or not ok3:
        return ("ERR ARG", False)
    frame = st.find(fid)
    if frame is None:
        return ("ERR NOTFOUND", False)
    before = frame.snapshot()
    nx = frame.x + dx
    ny = frame.y + dy
    if not st.fits(nx, ny, frame.w, frame.h):
        return ("ERR BOUNDS", False)
    frame.x = nx
    frame.y = ny
    st.history.append(("move", fid, before, None))
    return ("OK MOVE %d %d %d" % (fid, nx, ny), True)


def cmd_resize(st, tokens):
    if not P.arity(tokens, 4):
        return ("ERR ARG", False)
    fid, ok1 = P.parse_int(tokens[1])
    w, ok2 = P.parse_int(tokens[2])
    h, ok3 = P.parse_int(tokens[3])
    if not ok1 or not ok2 or not ok3:
        return ("ERR ARG", False)
    if not P.in_range(w, 1, 100000) or not P.in_range(h, 1, 100000):
        return ("ERR ARG", False)
    frame = st.find(fid)
    if frame is None:
        return ("ERR NOTFOUND", False)
    before = frame.snapshot()
    if not st.fits(frame.x, frame.y, w, h):
        return ("ERR BOUNDS", False)
    frame.w = w
    frame.h = h
    st.history.append(("resize", fid, before, None))
    return ("OK RESIZE %d %d %d" % (fid, w, h), True)


def cmd_effect(st, tokens):
    if not P.arity(tokens, 3):
        return ("ERR ARG", False)
    fid, ok = P.parse_int(tokens[1])
    if not ok:
        return ("ERR ARG", False)
    if not P.in_set(tokens[2], P.EFFECTS):
        return ("ERR EFFECT", False)
    frame = st.find(fid)
    if frame is None:
        return ("ERR NOTFOUND", False)
    before = frame.snapshot()
    frame.effect = tokens[2]
    st.history.append(("effect", fid, before, None))
    return ("OK EFFECT %d %s" % (fid, tokens[2]), True)


def cmd_delete(st, tokens):
    if not P.arity(tokens, 2):
        return ("ERR ARG", False)
    fid, ok = P.parse_int(tokens[1])
    if not ok:
        return ("ERR ARG", False)
    idx = st.index_of(fid)
    if idx < 0:
        return ("ERR NOTFOUND", False)
    frame = st.remove_at(idx)
    st.history.append(("delete", fid, None, (frame, idx)))
    return ("OK DELETE %d" % fid, True)
