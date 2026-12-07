"""Deterministic multi-key ranking for the RANK command."""

import parser as lex


def sort_key(unit):
    return (-unit.score, -unit.elims, unit.id)


def do_rank(st, toks):
    if len(toks) != 2:
        return [lex.err("ARGS")]
    ok, limit = lex.parse_int(toks[1], 1, 64)
    if not ok:
        return [lex.err("RANGE")]
    ranked = []
    for unit in st.fighters:
        if unit.score > 0:
            ranked.append(unit)
    ranked.sort(key=sort_key)
    shown = ranked[:limit]
    lines = ["RANK " + str(len(shown))]
    for pos, unit in enumerate(shown, 1):
        lines.append(
            "R " + str(pos) + " " + str(unit.id) + " " + unit.team
            + " " + str(unit.score) + " " + str(unit.elims)
        )
    return lines
