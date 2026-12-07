"""Listing and range queries over the palette store."""

from analytics import hue_of, lum_of, palette_stats
from parser import arity, parse_uint

PID_MIN = 1
PID_MAX = 999999


def show_one(pal):
    stats = palette_stats(pal["colors"])
    lines = ["P %d %s %s %d" % (pal["id"], pal["name"], pal["cat"], stats["n"])]
    index = 0
    for col in pal["colors"]:
        hue = hue_of(col)
        note = col["note"] if col["note"] else "-"
        lines.append("C %d %s %s %d %d"
                     % (index, col["hex"], note, lum_of(col), hue))
        index += 1
    return lines

def show_all(store):
    ids = store.ids()
    if not ids:
        return ["NONE"]
    lines = []
    for pid in ids:
        pal = store.palettes[pid]
        stats = palette_stats(pal["colors"])
        lines.append("L %d %s %d %d" % (pid, pal["cat"], stats["n"], stats["avg"]))
    return lines


def handle(store, toks):
    if not arity(toks, 1, 1):
        return ["ERR ARGS"]
    target = toks[1].upper()
    if target == "ALL":
        return show_all(store)
    pid = parse_uint(toks[1], PID_MIN, PID_MAX)
    if pid is None:
        return ["ERR ARGS"]
    pal = store.get(pid)
    if pal is None:
        return ["ERR NOENT"]
    return show_one(pal)
