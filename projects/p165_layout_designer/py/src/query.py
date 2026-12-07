"""Filtering, region scans and export listing for the layout document."""

from parser import OK_STATUS, int_error, parse_ints
from store import (COORD_MAX, H_FIELD, ID_FIELD, L_FIELD, SIZE_MAX, W_FIELD,
                   X_FIELD, Y_FIELD, bbox_contains)


def select_ids(shapes, x, y, w, h):
    ids = []
    for item in shapes:
        if bbox_contains(item, x, y, w, h):
            ids.append(item[ID_FIELD])
    ids.sort()
    return ids


def format_select(ids):
    if not ids:
        return "SEL 0 -"
    return "SEL %d %s" % (len(ids), ",".join(ids))


def apply_select(state, tokens):
    if len(tokens) != 5:
        return ["ERR ARG"]
    spec = [(0, COORD_MAX), (0, COORD_MAX), (1, SIZE_MAX), (1, SIZE_MAX)]
    status, values = parse_ints(tokens[1:], spec)
    if status != OK_STATUS:
        return [int_error(status)]
    ids = select_ids(state["shapes"], values[0], values[1], values[2], values[3])
    return [format_select(ids)]


def ordered_by_id(shapes):
    ordered = []
    for item in shapes:
        ordered.append(item)
    index = 1
    while index < len(ordered):
        cursor = index
        held = ordered[cursor]
        while cursor > 0 and ordered[cursor - 1][ID_FIELD] > held[ID_FIELD]:
            ordered[cursor] = ordered[cursor - 1]
            cursor -= 1
        ordered[cursor] = held
        index += 1
    return ordered


def format_shape(item):
    return "SHAPE %s %d %d %d %d %d" % (
        item[ID_FIELD], item[X_FIELD], item[Y_FIELD],
        item[W_FIELD], item[H_FIELD], item[L_FIELD])


def apply_export(state, tokens):
    if len(tokens) != 1:
        return ["ERR ARG"]
    shapes = state["shapes"]
    lines = ["EXPORT %d" % len(shapes)]
    for item in ordered_by_id(shapes):
        lines.append(format_shape(item))
    return lines
