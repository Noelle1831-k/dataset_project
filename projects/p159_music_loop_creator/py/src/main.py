"""stdin to stdout command loop for the Music Loop Creator."""

import sys

from analytics import build_stats
from history import History
from mutations import do_add, do_del, do_set, do_tempo
from parser import parse_int, split_line, valid_instrument
from query import filter_tracks
from ranking import ORDERS, order_tracks
from store import Store

MAX_UNDO_STEPS = 1000


def do_list(store, args):
    if len(args) != 3:
        return ["ERR ARGS"]
    instrument, min_bars_token, order = args
    instrument = instrument.lower()
    if instrument != "*" and not valid_instrument(instrument):
        return ["ERR INSTRUMENT"]
    min_bars = parse_int(min_bars_token, 0, 1000)
    if min_bars is None:
        return ["ERR RANGE"]
    order = order.lower()
    if order not in ORDERS:
        return ["ERR ORDER"]
    tracks = filter_tracks(store, instrument, min_bars)
    tracks = order_tracks(tracks, order)
    lines = []
    for track in tracks:
        lines.append("TRACK %s %s %d %d %d %d" % (
            track.id, track.instrument, track.beats, track.bars,
            track.gain, track.active))
    lines.append("END %d" % len(tracks))
    return lines


def do_undo(store, history, args):
    if len(args) != 1:
        return "ERR ARGS"
    steps = parse_int(args[0], 1, MAX_UNDO_STEPS)
    if steps is None:
        return "ERR RANGE"
    applied = history.undo(steps, store)
    return "OK UNDO %d %d" % (steps, applied)


def dispatch(store, history, tokens):
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "TEMPO":
        return [do_tempo(store, history, args)]
    if command == "ADD":
        return [do_add(store, history, args)]
    if command == "SET":
        return [do_set(store, history, args)]
    if command == "DEL":
        return [do_del(store, history, args)]
    if command == "UNDO":
        return [do_undo(store, history, args)]
    if command == "LIST":
        return do_list(store, args)
    if command == "STATS":
        if len(args) != 0:
            return ["ERR ARGS"]
        return [build_stats(store)]
    return ["ERR CMD"]


def main():
    store = Store()
    history = History()
    exit_ok = True
    for raw in sys.stdin:
        line = raw.strip()
        if line == "":
            continue
        tokens = split_line(line)
        if tokens[0].upper() in ("EOF", "QUIT"):
            break
        for output in dispatch(store, history, tokens):
            print(output)
    return 0 if exit_ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
