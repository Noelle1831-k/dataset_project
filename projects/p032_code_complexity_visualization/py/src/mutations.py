"""State transitions for ADD, UPDATE, and DELETE commands."""

import history
import parser
import ranking
import store


def _code(text):
    return "ERR " + text


def add(state, tokens):
    if len(tokens) != 7:
        return _code("SYNTAX")
    ident = parser.parse_int(tokens[1])
    if ident is None:
        return _code("SYNTAX")
    if ident < 1 or ident > 1000000:
        return _code("VALUE")
    parent = 0
    if tokens[2] != "-":
        parent = parser.parse_int(tokens[2])
        if parent is None:
            return _code("SYNTAX")
        if parent < 1 or parent > 1000000:
            return _code("VALUE")
    if not parser.valid_name(tokens[3]):
        return _code("SYNTAX")
    parsed = parser.metrics(tokens[4:7])
    if parsed is None:
        return _code("SYNTAX")
    if parsed == "VALUE":
        return _code("VALUE")
    if store.get_item(state, ident) is not None:
        return _code("DUP_ID")
    if parent != 0 and store.get_item(state, parent) is None:
        return _code("PARENT")
    history.record(state, "ADD", store.snapshot(state))
    item = store.create_item(state, ident, parent, tokens[3], *parsed)
    return "OK ADD %d %d" % (ident, ranking.score(state, item))


def update(state, tokens):
    if len(tokens) != 5:
        return _code("SYNTAX")
    ident = parser.parse_int(tokens[1])
    if ident is None:
        return _code("SYNTAX")
    if ident < 1 or ident > 1000000:
        return _code("VALUE")
    parsed = parser.metrics(tokens[2:5])
    if parsed is None:
        return _code("SYNTAX")
    if parsed == "VALUE":
        return _code("VALUE")
    item = store.get_item(state, ident)
    if item is None:
        return _code("NOT_FOUND")
    history.record(state, "UPDATE", store.snapshot(state))
    item["loc"], item["cc"], item["dup"] = parsed
    return "OK UPDATE %d %d" % (ident, ranking.score(state, item))


def delete(state, tokens):
    if len(tokens) != 2:
        return _code("SYNTAX")
    ident = parser.parse_int(tokens[1])
    if ident is None:
        return _code("SYNTAX")
    if ident < 1 or ident > 1000000:
        return _code("VALUE")
    if store.get_item(state, ident) is None:
        return _code("NOT_FOUND")
    if store.has_children(state, ident):
        return _code("CHILDREN")
    history.record(state, "DELETE", store.snapshot(state))
    store.delete_item(state, ident)
    return "OK DELETE %d" % ident
