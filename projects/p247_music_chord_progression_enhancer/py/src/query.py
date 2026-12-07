"""Harmonic lookups, function predicates and the SHOW range scan."""

from parser import EXTS_ADD, render_chord, valid_id

BASE_MAJOR = [0, 20, 15, 10, 25, 5, 35]
BASE_MINOR = [0, 30, 15, 12, 25, 8, 35]
DIATONIC_MAJOR = [False, True, True, False, False, True, True]
DIATONIC_MINOR = [True, True, False, True, True, False, False]
FUNCS = ["TONIC", "SUBDOMINANT", "DOMINANT"]


def base_table(mode):
    return BASE_MAJOR if mode == "major" else BASE_MINOR


def diatonic_minor(mode, deg):
    if deg < 0 or deg > 6:
        return False
    table = DIATONIC_MAJOR if mode == "major" else DIATONIC_MINOR
    return table[deg]


def func_class(deg):
    if deg == 0 or deg == 2 or deg == 5:
        return "TONIC"
    if deg == 1 or deg == 3:
        return "SUBDOMINANT"
    return "DOMINANT"


def chord_tension(ch, mode):
    """Integer tension points for a single chord inside a mode."""
    base = base_table(mode)
    total = base[ch["deg"]] + EXTS_ADD[ch["ext"]] + ch["bass"] * 12
    if ch["minor"] != diatonic_minor(mode, ch["deg"]):
        total += 8
    return total


def progression_tension(prog):
    total = 0
    table = base_table(prog["mode"])
    for ch in prog["chords"]:
        total += table[ch["deg"]] + EXTS_ADD[ch["ext"]] + ch["bass"] * 12
        if ch["minor"] != diatonic_minor(prog["mode"], ch["deg"]):
            total += 8
    return total


def op_show(store, args):
    if len(args) < 1 or len(args) > 2:
        return ["ERR SYNTAX"]
    pid = args[0]
    if not valid_id(pid):
        return ["ERR ID"]
    prog = store.get(pid)
    if prog is None:
        return ["ERR NO_PROGRESSION"]
    want = None
    if len(args) == 2:
        want = args[1]
        if want not in FUNCS:
            return ["ERR ARG"]
    chords = prog["chords"]
    lines = ["SHOW " + pid + " " + str(len(chords))]
    pos = 0
    for ch in chords:
        pos += 1
        tag = func_class(ch["deg"])
        if want is not None and tag != want:
            continue
        body = render_chord(ch) + " " + tag + " " + str(chord_tension(ch, prog["mode"]))
        lines.append("CHORD " + str(pos) + " " + body)
    return lines
