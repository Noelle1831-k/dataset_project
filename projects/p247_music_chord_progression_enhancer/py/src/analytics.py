"""Aggregate harmony metrics: tension, cadence, score and global STATS."""

from parser import valid_id
from query import func_class, progression_tension

CADENCE_AUTHENTIC = 100
CADENCE_PLAGAL = 60
CADENCE_DECEPTIVE = 35


def cadence_bonus(chords):
    if len(chords) < 2:
        return 0
    prev = chords[len(chords) - 2]["deg"]
    last = chords[len(chords) - 1]["deg"]
    if prev == 4 and last == 0:
        return CADENCE_AUTHENTIC
    if prev == 3 and last == 0:
        return CADENCE_PLAGAL
    if prev == 4 and last == 5:
        return CADENCE_DECEPTIVE
    return 0


def unique_degrees(chords):
    seen = {}
    for ch in chords:
        seen[ch["deg"]] = True
    return len(seen)


def func_counts(chords):
    counts = [0, 0, 0]
    for ch in chords:
        tag = func_class(ch["deg"])
        if tag == "TONIC":
            counts[0] += 1
        elif tag == "SUBDOMINANT":
            counts[1] += 1
        else:
            counts[2] += 1
    return counts


def progression_score(prog):
    chords = prog["chords"]
    tension = progression_tension(prog)
    bonus = cadence_bonus(chords)
    uniq = unique_degrees(chords)
    length = len(chords)
    capped = length if length < 8 else 8
    return 500 + bonus + uniq * 12 + capped * 8 - tension // 2


def op_analyze(store, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    pid = args[0]
    if not valid_id(pid):
        return ["ERR ID"]
    prog = store.get(pid)
    if prog is None:
        return ["ERR NO_PROGRESSION"]
    chords = prog["chords"]
    counts = func_counts(chords)
    head = "ANALYZE " + pid + " " + prog["key"] + " " + prog["mode"]
    head += " " + str(len(chords)) + " " + str(progression_tension(prog))
    head += " " + str(cadence_bonus(chords)) + " " + str(unique_degrees(chords))
    head += " " + str(progression_score(prog))
    return [
        head,
        "FUNC TONIC " + str(counts[0]),
        "FUNC SUBDOMINANT " + str(counts[1]),
        "FUNC DOMINANT " + str(counts[2]),
    ]


def op_stats(store, args):
    if len(args) != 0:
        return ["ERR SYNTAX"]
    progs = store.count()
    chords = store.total_chords()
    longest = store.longest()
    avg = 0 if progs == 0 else chords // progs
    authentic = 0
    for pid in store.ids():
        if cadence_bonus(store.get(pid)["chords"]) == CADENCE_AUTHENTIC:
            authentic += 1
    return ["STATS " + str(progs) + " " + str(chords) + " " + str(avg) + " " + str(longest) + " " + str(authentic)]
