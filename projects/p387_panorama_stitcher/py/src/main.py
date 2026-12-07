"""Stdin -> stdout command loop for the panorama stitcher."""

import sys

import analytics
import mutations
import query
from history import History
from parser import parse_bounded, split_tokens
from ranking import rank_ids
from store import Store

CAPACITY = 256


def dispatch(store, history, command, tokens):
    if command == "ADD":
        error = mutations.apply_add(store, history, tokens)
        if error is not None:
            return ["ERR " + error]
        frame = store.find(tokens[1])
        return ["OK ADD %s %d %d %d %d %d" % (frame.fid, frame.x, frame.y,
                                               frame.w, frame.h, frame.lum)]
    if command == "MOVE":
        error = mutations.apply_move(store, history, tokens)
        if error is not None:
            return ["ERR " + error]
        frame = store.find(tokens[1])
        return ["OK MOVE %s %d %d" % (frame.fid, frame.x, frame.y)]
    if command == "EXPOSE":
        error = mutations.apply_expose(store, history, tokens)
        if error is not None:
            return ["ERR " + error]
        frame = store.find(tokens[1])
        return ["OK EXPOSE %s %d" % (frame.fid, frame.lum)]
    if command == "ALIGN":
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        tolerance = parse_bounded(tokens[1], 0, 1000000)
        if tolerance is None:
            return ["ERR ARG"]
        shifted, total, seams, span = mutations.align_frames(store, history,
                                                             tolerance)
        return ["OK ALIGN %d %d %d %d" % (shifted, total, seams, span)]
    if command == "QUERY":
        region, error = query.parse_region(tokens)
        if error is not None:
            return ["ERR " + error]
        hits = query.range_scan(store, region)
        return [analytics.ids_line("OK QUERY", hits)]
    if command == "RANK":
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        limit = parse_bounded(tokens[1], 1, CAPACITY)
        if limit is None:
            return ["ERR ARG"]
        return [analytics.ids_line("OK RANK", rank_ids(store, limit))]
    if command == "STATS":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        return [analytics.stats_line(analytics.compute_stats(store))]
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        replayed = history.undo(store)
        if replayed is None:
            return ["ERR EMPTY_HISTORY"]
        return ["OK UNDO %d" % replayed]
    return ["ERR CMD"]


def run(text):
    store = Store()
    history = History()
    lines = []
    for raw in text.splitlines():
        line = raw.strip()
        if not line:
            continue
        tokens = split_tokens(line)
        command = tokens[0].upper()
        if command == "QUIT":
            break
        lines.extend(dispatch(store, history, command, tokens))
    return lines


def main():
    text = sys.stdin.read()
    for line in run(text):
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
