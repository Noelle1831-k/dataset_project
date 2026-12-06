"""Filtering and ordered listing of placed photos."""

import parser as P
import store


def matching_effect(toks):
    if len(toks) == 1:
        return (True, -1)
    token = toks[1]
    if token == "-":
        return (True, -1)
    value = P.to_int(token)
    if value is None:
        return (False, 0)
    if not P.in_range(value, 0, store.MAX_EFFECT):
        return (False, 0)
    return (True, value)


def handle(state, toks):
    if not P.argc_is(toks, (1, 2)):
        return ["ERR E_SYNTAX"]
    if not state["ready"]:
        return ["ERR E_STATE"]
    ok, effect = matching_effect(toks)
    if not ok:
        return ["ERR E_ARG"]
    rows = []
    for it in state["items"]:
        if effect >= 0 and it["effect"] != effect:
            continue
        rows.append(it)
    rows.sort(key=lambda it: it["id"])
    lines = ["LIST %d" % len(rows)]
    for it in rows:
        area = it["w"] * it["h"]
        lines.append("%s %d %d %d %d %d %d %d" % (
            it["id"], it["x"], it["y"], it["w"], it["h"],
            it["border"], it["effect"], area))
    return lines
