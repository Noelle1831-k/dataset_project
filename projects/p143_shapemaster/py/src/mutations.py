"""State transitions: create, translate, restyle, group and align."""

import history
import parser
import store


def fail(code):
    return "ERR " + code


def op_add(state, tokens):
    if len(tokens) != 7:
        return fail("SYNTAX")
    sid = parser.parse_int(tokens[0])
    kind = tokens[1]
    rest = parser.parse_args(tokens[2:], 5)
    if sid is None or rest is None:
        return fail("SYNTAX")
    if not parser.valid_type(kind):
        return fail("TYPE")
    x, y, w, h, color = rest
    code = parser.check_shape_args([sid, x, y, w, h, color])
    if code is not None:
        return fail(code)
    if store.find_shape(state, sid) is not None:
        return fail("DUP_ID")
    shape = store.new_shape(sid, kind, x, y, w, h, color, state["sequence"] + 1)
    shape["area"] = store.shape_area(shape)
    history.push(state)
    store.add_shape(state, shape)
    return "OK ADD %d" % sid


def op_move(state, tokens):
    if len(tokens) != 3:
        return fail("SYNTAX")
    values = parser.parse_args(tokens, 3)
    if values is None:
        return fail("SYNTAX")
    sid, dx, dy = values
    if not parser.valid_coord(dx) or not parser.valid_coord(dy):
        return fail("RANGE")
    shape = store.find_shape(state, sid)
    if shape is None:
        return fail("NO_ID")
    nx = shape["x"] + dx
    ny = shape["y"] + dy
    if not parser.valid_coord(nx) or not parser.valid_coord(ny):
        return fail("RANGE")
    history.push(state)
    shape["x"] = nx
    shape["y"] = ny
    return "OK MOVE %d %d %d" % (sid, nx, ny)


def op_style(state, tokens):
    if len(tokens) != 2:
        return fail("SYNTAX")
    values = parser.parse_args(tokens, 2)
    if values is None:
        return fail("SYNTAX")
    sid, color = values
    if not parser.valid_color(color):
        return fail("RANGE")
    shape = store.find_shape(state, sid)
    if shape is None:
        return fail("NO_ID")
    history.push(state)
    shape["color"] = color
    return "OK STYLE %d %d" % (sid, color)


def op_group(state, tokens):
    if len(tokens) < 2:
        return fail("SYNTAX")
    gid = parser.parse_int(tokens[0])
    if not parser.valid_group(gid):
        return fail("RANGE")
    ids = []
    for tok in tokens[1:]:
        sid = parser.parse_int(tok)
        if not parser.valid_id(sid):
            return fail("RANGE")
        if store.find_shape(state, sid) is None:
            return fail("NO_ID")
        ids.append(sid)
    history.push(state)
    for sid in ids:
        shape = store.find_shape(state, sid)
        if shape is not None:
            shape["group"] = gid
    return "OK GROUP %d %d" % (gid, len(ids))


def op_align(state, tokens):
    if len(tokens) < 3:
        return fail("SYNTAX")
    axis = parser.parse_axis(tokens[0])
    if axis is None:
        return fail("ARG")
    value = parser.parse_int(tokens[1])
    if not parser.valid_coord(value):
        return fail("RANGE")
    ids = []
    for tok in tokens[2:]:
        sid = parser.parse_int(tok)
        if not parser.valid_id(sid):
            return fail("RANGE")
        if store.find_shape(state, sid) is None:
            return fail("NO_ID")
        ids.append(sid)
    history.push(state)
    for sid in ids:
        shape = store.find_shape(state, sid)
        if shape is not None:
            shape[axis] = value
    return "OK ALIGN %s %d %d" % (axis, value, len(ids))


def op_delete(state, tokens):
    """Remove a shape; the snapshot keeps it recoverable through UNDO."""
    if len(tokens) != 1:
        return fail("SYNTAX")
    sid = parser.parse_int(tokens[0])
    if sid is None:
        return fail("SYNTAX")
    if not parser.valid_id(sid):
        return fail("RANGE")
    if store.find_shape(state, sid) is None:
        return fail("NO_ID")
    history.push(state)
    del state["shapes"][sid]
    return "OK DEL %d" % sid
