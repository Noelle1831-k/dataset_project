"""Create, update and delete transitions with invariant checks."""

from parser import valid_id, parse_int, parse_pattern, ROOT_MIN, ROOT_MAX
from store import Scale


def ok_line(verb, pattern):
    return "OK " + verb + " " + str(len(pattern)) + " " + str(pattern[-1])


def cmd_define(store, history, tokens):
    if len(tokens) != 4:
        return "ERR ARG"
    scale_id = tokens[1]
    if not valid_id(scale_id):
        return "ERR ID"
    parsed, root = parse_int(tokens[2])
    if not parsed:
        return "ERR ARG"
    if root < ROOT_MIN or root > ROOT_MAX:
        return "ERR ARG"
    pattern = parse_pattern(tokens[3])
    if pattern is None:
        return "ERR PATTERN"
    if store.has(scale_id):
        return "ERR DUP"
    store.put(Scale(scale_id, root, pattern))
    history.record_create(scale_id)
    return "OK DEFINE " + scale_id + " " + str(len(pattern)) + " " + str(pattern[-1])


def cmd_update(store, history, tokens):
    if len(tokens) != 4:
        return "ERR ARG"
    scale_id = tokens[1]
    if not valid_id(scale_id):
        return "ERR ID"
    parsed, root = parse_int(tokens[2])
    if not parsed:
        return "ERR ARG"
    if root < ROOT_MIN or root > ROOT_MAX:
        return "ERR ARG"
    pattern = parse_pattern(tokens[3])
    if pattern is None:
        return "ERR PATTERN"
    scale = store.get(scale_id)
    if scale is None:
        return "ERR NOENT"
    history.record_update(scale_id, scale.root, scale.pattern)
    scale.root = root
    scale.pattern = list(pattern)
    return "OK UPDATE " + scale_id + " " + str(len(pattern)) + " " + str(pattern[-1])


def cmd_delete(store, history, tokens):
    if len(tokens) != 2:
        return "ERR ARG"
    scale_id = tokens[1]
    if not valid_id(scale_id):
        return "ERR ID"
    scale = store.get(scale_id)
    if scale is None:
        return "ERR NOENT"
    history.record_delete(scale_id, scale.root, scale.pattern)
    store.remove(scale_id)
    return "OK DELETE " + scale_id
