"""State transitions for LOAD / ADD / SET / DEL plus invariant checks."""

from parser import parse_chord, parse_int, parse_key, parse_mode, render_chord, split_chords, valid_id
from store import MAX_CHORDS, MAX_PROGS


def fail(code):
    return [code]


def op_load(store, hist, args):
    if len(args) != 4:
        return fail("ERR SYNTAX")
    pid, key, mode, chord_text = args
    if not valid_id(pid):
        return fail("ERR ID")
    if parse_key(key) is None:
        return fail("ERR KEY")
    if parse_mode(mode) is None:
        return fail("ERR MODE")
    chords = split_chords(chord_text)
    if chords is None:
        return fail("ERR CHORD")
    if len(chords) > MAX_CHORDS:
        return fail("ERR LIMIT")
    if store.exists(pid):
        return fail("ERR DUP_ID")
    if store.count() >= MAX_PROGS:
        return fail("ERR LIMIT")
    hist.record_load(pid)
    store.create(pid, key, mode, chords)
    return ["OK LOAD " + pid + " " + str(len(chords))]


def op_add(store, hist, args):
    if len(args) != 3:
        return fail("ERR SYNTAX")
    pid, pos_text, chord_text = args
    if not valid_id(pid):
        return fail("ERR ID")
    prog = store.get(pid)
    if prog is None:
        return fail("ERR NO_PROGRESSION")
    pos = parse_int(pos_text)
    if pos is None:
        return fail("ERR ARG")
    ch = parse_chord(chord_text)
    if ch is None:
        return fail("ERR CHORD")
    n = len(prog["chords"])
    if pos < 1 or pos > n + 1:
        return fail("ERR RANGE")
    if n >= MAX_CHORDS:
        return fail("ERR LIMIT")
    hist.record_edit(pid, prog["chords"])
    prog["chords"].insert(pos - 1, ch)
    return ["OK ADD " + pid + " " + str(pos) + " " + str(n + 1)]


def op_set(store, hist, args):
    if len(args) != 3:
        return fail("ERR SYNTAX")
    pid, pos_text, chord_text = args
    if not valid_id(pid):
        return fail("ERR ID")
    prog = store.get(pid)
    if prog is None:
        return fail("ERR NO_PROGRESSION")
    pos = parse_int(pos_text)
    if pos is None:
        return fail("ERR ARG")
    ch = parse_chord(chord_text)
    if ch is None:
        return fail("ERR CHORD")
    n = len(prog["chords"])
    if pos < 1 or pos > n:
        return fail("ERR RANGE")
    hist.record_edit(pid, prog["chords"])
    prog["chords"][pos - 1] = ch
    return ["OK SET " + pid + " " + str(pos) + " " + render_chord(ch)]


def op_del(store, hist, args):
    if len(args) != 2:
        return fail("ERR SYNTAX")
    pid, pos_text = args
    if not valid_id(pid):
        return fail("ERR ID")
    prog = store.get(pid)
    if prog is None:
        return fail("ERR NO_PROGRESSION")
    pos = parse_int(pos_text)
    if pos is None:
        return fail("ERR ARG")
    n = len(prog["chords"])
    if pos < 1 or pos > n:
        return fail("ERR RANGE")
    hist.record_edit(pid, prog["chords"])
    del prog["chords"][pos - 1]
    return ["OK DEL " + pid + " " + str(n - 1)]
