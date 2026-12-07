"""State transitions for grid setup, shape creation, move, resize and align."""

from history import push
from parser import OK_STATUS, int_error, parse_ints, valid_id
from store import (COORD_MAX, GRID_MAX, H_FIELD, LAYER_MAX, MAX_SHAPES, SIZE_MAX,
                   W_FIELD, X_FIELD, Y_FIELD, find_index, shape)


def apply_grid(state, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    status, values = parse_ints(tokens[1:], [(0, GRID_MAX)])
    if status != OK_STATUS:
        return [int_error(status)]
    push(state, "GRID")
    state["grid"] = values[0]
    return ["OK GRID %d" % values[0]]


def apply_define(state, tokens):
    if len(tokens) != 7:
        return ["ERR ARG"]
    if not valid_id(tokens[1]):
        return ["ERR ARG"]
    spec = [(0, COORD_MAX), (0, COORD_MAX), (1, SIZE_MAX), (1, SIZE_MAX), (0, LAYER_MAX)]
    status, values = parse_ints(tokens[2:], spec)
    if status != OK_STATUS:
        return [int_error(status)]
    shapes = state["shapes"]
    if find_index(shapes, tokens[1]) >= 0:
        return ["ERR DUPLICATE"]
    if len(shapes) >= MAX_SHAPES:
        return ["ERR LIMIT"]
    push(state, "DEFINE")
    shapes.append(shape(tokens[1], values[0], values[1], values[2], values[3], values[4]))
    return ["OK DEFINE " + tokens[1]]


def apply_move(state, tokens):
    if len(tokens) != 4:
        return ["ERR ARG"]
    if not valid_id(tokens[1]):
        return ["ERR ARG"]
    status, values = parse_ints(tokens[2:], [(0, COORD_MAX), (0, COORD_MAX)])
    if status != OK_STATUS:
        return [int_error(status)]
    index = find_index(state["shapes"], tokens[1])
    if index < 0:
        return ["ERR NOT_FOUND"]
    push(state, "MOVE")
    item = state["shapes"][index]
    item[X_FIELD] = values[0]
    item[Y_FIELD] = values[1]
    return ["OK MOVE " + tokens[1]]


def apply_resize(state, tokens):
    if len(tokens) != 4:
        return ["ERR ARG"]
    if not valid_id(tokens[1]):
        return ["ERR ARG"]
    status, values = parse_ints(tokens[2:], [(1, SIZE_MAX), (1, SIZE_MAX)])
    if status != OK_STATUS:
        return [int_error(status)]
    index = find_index(state["shapes"], tokens[1])
    if index < 0:
        return ["ERR NOT_FOUND"]
    push(state, "RESIZE")
    item = state["shapes"][index]
    item[W_FIELD] = values[0]
    item[H_FIELD] = values[1]
    return ["OK RESIZE " + tokens[1]]


def apply_align(state, tokens):
    if len(tokens) < 4:
        return ["ERR ARG"]
    axis = tokens[1].upper()
    if axis != "X" and axis != "Y":
        return ["ERR ARG"]
    if not valid_id(tokens[2]):
        return ["ERR ARG"]
    ids = tokens[3:]
    for target in ids:
        if not valid_id(target):
            return ["ERR ARG"]
    shapes = state["shapes"]
    anchor = find_index(shapes, tokens[2])
    if anchor < 0:
        return ["ERR NOT_FOUND"]
    targets = []
    for target in ids:
        index = find_index(shapes, target)
        if index < 0:
            return ["ERR NOT_FOUND"]
        targets.append(index)
    push(state, "ALIGN")
    base = shapes[anchor]
    for index in targets:
        if axis == "X":
            shapes[index][X_FIELD] = base[X_FIELD]
        else:
            shapes[index][Y_FIELD] = base[Y_FIELD]
    return ["OK ALIGN %d" % len(targets)]
