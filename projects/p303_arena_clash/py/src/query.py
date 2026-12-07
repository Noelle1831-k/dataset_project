"""Filtering scans (QUERY) and the STATE snapshot printer."""

import parser as lex


def do_query(st, toks):
    if len(toks) != 3:
        return [lex.err("ARGS")]
    teamword = lex.upper_word(toks[1])
    if teamword != "ALL" and teamword != "RED" and teamword != "BLUE":
        return [lex.err("TEAM")]
    zone = 0
    if lex.upper_word(toks[2]) != "ANY":
        ok, zone = lex.parse_int(toks[2], 1, 4)
        if not ok:
            return [lex.err("RANGE")]
    rows = []
    for unit in st.fighters:
        if not unit.alive():
            continue
        if teamword != "ALL" and unit.team != teamword:
            continue
        if zone != 0 and unit.zone != zone:
            continue
        rows.append(unit)
    rows.sort(key=lambda unit: unit.id)
    lines = ["LIST " + str(len(rows))]
    for unit in rows:
        lines.append(
            "F " + str(unit.id) + " " + unit.team + " " + str(unit.hp) + " " + str(unit.maxhp)
            + " " + str(unit.atk) + " " + str(unit.armor) + " " + str(unit.speed)
            + " " + str(unit.zone) + " " + str(unit.score) + " " + str(unit.elims)
        )
    return lines


def do_state(st, toks):
    if len(toks) != 1:
        return [lex.err("ARGS")]
    mode = st.mode if st.mode != "-" else "-"
    flag_txt = str(st.flag) if st.flag > 0 else "-"
    return [
        "STATE " + mode + " " + str(st.tick) + " " + str(st.budget)
        + " " + str(len(st.fighters)) + " " + flag_txt
    ]
