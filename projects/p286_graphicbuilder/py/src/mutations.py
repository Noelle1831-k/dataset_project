"""Create, replace, and delete transitions with domain validation."""

from parser import integer_args, parse_int, require_count, within
from store import clone_shape, find_index, make_shape, remove_at, get_shape
from history import record_add, record_delete, record_update

LIMIT = 1000000


def valid_id(shape_id):
    return shape_id > 0


def valid_geometry(x, y, w, h, color, opacity):
    """Centralized domain guard shared by ADD and SET."""
    if not within(x, -LIMIT, LIMIT) or not within(y, -LIMIT, LIMIT):
        return False
    if not within(w, 1, LIMIT) or not within(h, 1, LIMIT):
        return False
    if not within(color, 0, 255) or not within(opacity, 1, 1000):
        return False
    return True


def add_shape(state, args):
    """ADD id layer x y w h color opacity."""
    if not require_count(args, 8):
        return "ERR SYNTAX"
    values = integer_args(args)
    if values is None:
        return "ERR SYNTAX"
    shape_id, layer, x, y, w, h, color, opacity = values
    if not valid_id(shape_id) or not within(layer, 0, 9):
        return "ERR DOMAIN"
    if not valid_geometry(x, y, w, h, color, opacity):
        return "ERR DOMAIN"
    if find_index(state["shapes"], shape_id) >= 0:
        return "ERR EXISTS"
    record_add(state, shape_id)
    shape = make_shape(shape_id, layer, x, y, w, h, color, opacity)
    state["shapes"].append(shape)
    return "OK " + str(shape_id)


def update_shape(state, args):
    """SET id x y w h color opacity."""
    if not require_count(args, 7):
        return "ERR SYNTAX"
    values = integer_args(args)
    if values is None:
        return "ERR SYNTAX"
    shape_id, x, y, w, h, color, opacity = values
    if not valid_id(shape_id):
        return "ERR DOMAIN"
    if not valid_geometry(x, y, w, h, color, opacity):
        return "ERR DOMAIN"
    shape = get_shape(state["shapes"], shape_id)
    if shape is None:
        return "ERR NOT_FOUND"
    record_update(state, shape)
    shape["x"] = x
    shape["y"] = y
    shape["w"] = w
    shape["h"] = h
    shape["color"] = color
    shape["opacity"] = opacity
    return "OK " + str(shape_id)


def delete_shape(state, args):
    """DEL id."""
    if not require_count(args, 1):
        return "ERR SYNTAX"
    try:
        shape_id = parse_int(args[0])
    except ValueError:
        return "ERR SYNTAX"
    if not valid_id(shape_id):
        return "ERR DOMAIN"
    index = find_index(state["shapes"], shape_id)
    if index < 0:
        return "ERR NOT_FOUND"
    before = clone_shape(state["shapes"][index])
    record_delete(state, index, before)
    remove_at(state["shapes"], index)
    return "OK " + str(shape_id)
