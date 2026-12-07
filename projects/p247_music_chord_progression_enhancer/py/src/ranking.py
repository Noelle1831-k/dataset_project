"""Deterministic candidate ordering: progression ranks and SUGGEST lists."""

from parser import EXTS, EXTS_ADD, parse_int, render_chord, valid_id
from query import base_table, diatonic_minor
from analytics import progression_score

KINDS = ["EXT", "SUB", "INV"]


def op_rank(store, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    k = parse_int(args[0])
    if k is None:
        return ["ERR ARG"]
    if k < 1:
        return ["ERR RANGE"]
    rows = []
    for pid in store.ids():
        rows.append((pid, progression_score(store.get(pid))))
    rows.sort(key=lambda row: (-row[1], row[0]))
    limit = k
    if limit > len(rows):
        limit = len(rows)
    lines = ["RANK " + str(limit)]
    i = 0
    while i < limit:
        lines.append("ROW " + str(i + 1) + " " + rows[i][0] + " " + str(rows[i][1]))
        i += 1
    return lines


def ext_candidates(ch):
    out = []
    cur = ch["ext"]
    for e in range(1, len(EXTS)):
        if e == cur:
            continue
        alt = {"deg": ch["deg"], "minor": ch["minor"], "ext": e, "bass": ch["bass"]}
        if e == 5:
            alt["minor"] = True
        out.append((EXTS_ADD[e] - EXTS_ADD[cur], e, render_chord(alt)))
    out.sort(key=lambda row: (row[0], row[1]))
    return out


def sub_candidates(ch, mode):
    table = base_table(mode)
    out = []
    for step in (2, 3, 4):
        deg = (ch["deg"] + step) % 7
        minor = diatonic_minor(mode, deg)
        alt = {"deg": deg, "minor": minor, "ext": 0, "bass": ch["bass"]}
        cost = abs(table[deg] - table[ch["deg"]])
        if minor != ch["minor"]:
            cost += 6
        out.append((cost, deg, render_chord(alt)))
    out.sort(key=lambda row: (row[0], row[1]))
    return out


def inv_candidates(ch):
    out = []
    for b in range(1, 4):
        if b == ch["bass"]:
            continue
        alt = {"deg": ch["deg"], "minor": ch["minor"], "ext": ch["ext"], "bass": b}
        out.append((abs(b - ch["bass"]) * 12, b, render_chord(alt)))
    out.sort(key=lambda row: (row[0], row[1]))
    return out


def op_suggest(store, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    pid, pos_text, kind = args
    if not valid_id(pid):
        return ["ERR ID"]
    prog = store.get(pid)
    if prog is None:
        return ["ERR NO_PROGRESSION"]
    pos = parse_int(pos_text)
    if pos is None:
        return ["ERR ARG"]
    if kind not in KINDS:
        return ["ERR ARG"]
    n = len(prog["chords"])
    if pos < 1 or pos > n:
        return ["ERR RANGE"]
    ch = prog["chords"][pos - 1]
    if kind == "EXT":
        cands = ext_candidates(ch)
        keep = 4
    elif kind == "SUB":
        cands = sub_candidates(ch, prog["mode"])
        keep = 3
    else:
        cands = inv_candidates(ch)
        keep = 3
    if keep > len(cands):
        keep = len(cands)
    lines = ["SUGGEST " + pid + " " + str(pos) + " " + kind + " " + str(keep)]
    i = 0
    while i < keep:
        lines.append("CAND " + str(i + 1) + " " + cands[i][2] + " " + str(cands[i][0]))
        i += 1
    return lines
