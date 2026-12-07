"""Create, update and delete state transitions with invariant checks."""

import history
import parser
import store

FIELD_BOUNDS = {
    "dist": (0, 100000),
    "radius": (0, 100000),
    "moons": (0, 1000),
}


def command_add(state, tokens):
    if len(tokens) != 7:
        return "ARG_COUNT"
    body_id = tokens[1]
    if not parser.valid_id(body_id):
        return "ID"
    name = tokens[2]
    if not parser.valid_name(name):
        return "NAME"
    body_type = tokens[3]
    if not parser.valid_type(body_type):
        return "TYPE"
    dist = parser.parse_range(tokens[4], 0, 100000)
    if dist is None:
        return "VALUE"
    radius = parser.parse_range(tokens[5], 0, 100000)
    if radius is None:
        return "VALUE"
    moons = parser.parse_range(tokens[6], 0, 1000)
    if moons is None:
        return "VALUE"
    body = store.build_body(body_id, name, body_type, dist, radius, moons)
    if not state.insert(body):
        return "DUP"
    history.record_add(state, body_id)
    print("OK ADD " + body_id)
    return None


def command_update(state, tokens):
    if len(tokens) != 4:
        return "ARG_COUNT"
    body_id = tokens[1]
    if not parser.valid_id(body_id):
        return "ID"
    body = state.find(body_id)
    if body is None:
        return "NOT_FOUND"
    field = tokens[2]
    if not parser.valid_field(field):
        return "FIELD"
    text = tokens[3]
    if field == "name":
        if not parser.valid_name(text):
            return "NAME"
        new_value = text
    elif field == "type":
        if not parser.valid_type(text):
            return "TYPE"
        new_value = text
    else:
        low, high = FIELD_BOUNDS[field]
        new_value = parser.parse_range(text, low, high)
        if new_value is None:
            return "VALUE"
    history.record_update(state, body)
    body[field] = new_value
    print("OK UPDATE " + body_id)
    return None


def command_delete(state, tokens):
    if len(tokens) != 2:
        return "ARG_COUNT"
    body_id = tokens[1]
    if not parser.valid_id(body_id):
        return "ID"
    body = state.find(body_id)
    if body is None:
        return "NOT_FOUND"
    history.record_delete(state, body)
    state.remove(body_id)
    print("OK DELETE " + body_id)
    return None
