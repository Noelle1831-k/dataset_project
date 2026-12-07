"""stdin/stdout command router for the video editing assistant."""

import sys

from parser import arity, command_of, parse_int, split_line, valid_id
from store import Store
from history import History
from mutations import add_clip, delete_clip, edit_clip, undo_clip
from query import format_listing, list_clips
from ranking import ranked_clips, score_of
from analytics import build_stats, format_stats


def dispatch(tokens, store, history):
    command = command_of(tokens)
    if command == "ADD":
        if not arity(tokens, 5):
            return ["ERR SYNTAX"]
        duration = parse_int(tokens[2], 1000, 86400000)
        quality = parse_int(tokens[3], 0, 100)
        cuts = parse_int(tokens[4], 0, 1000)
        if not valid_id(tokens[1]) or duration is None or quality is None or cuts is None:
            return ["ERR ARG"]
        return [add_clip(store, history, tokens[1], duration, quality, cuts)]
    if command == "EDIT":
        if not arity(tokens, 5):
            return ["ERR SYNTAX"]
        clip = store.find(tokens[1]) if len(tokens) > 1 else None
        cut_ms = parse_int(tokens[2], 0, 86400000)
        transition = parse_int(tokens[3], 0, 2000)
        boost = parse_int(tokens[4], 0, 100)
        if not valid_id(tokens[1]) or cut_ms is None or transition is None or boost is None:
            return ["ERR ARG"]
        if clip is not None and cut_ms > clip["duration_ms"] - 1000:
            return ["ERR ARG"]
        return [edit_clip(store, history, tokens[1], cut_ms, transition, boost)]
    if command == "DEL":
        if not arity(tokens, 2):
            return ["ERR SYNTAX"]
        if not valid_id(tokens[1]):
            return ["ERR ARG"]
        return [delete_clip(store, history, tokens[1])]
    if command == "UNDO":
        if not arity(tokens, 1):
            return ["ERR SYNTAX"]
        return [undo_clip(store, history)]
    if command == "LIST":
        if not arity(tokens, 2):
            return ["ERR SYNTAX"]
        threshold = parse_int(tokens[1], 0, 10000)
        if threshold is None:
            return ["ERR ARG"]
        return format_listing(list_clips(store, threshold))
    if command == "RANK":
        if not arity(tokens, 2):
            return ["ERR SYNTAX"]
        wanted = parse_int(tokens[1], 1, 2048)
        if wanted is None:
            return ["ERR ARG"]
        clips = ranked_clips(store, wanted)
        lines = ["RANK {}".format(len(clips))]
        position = 1
        for item in clips:
            lines.append("{} {} {}".format(position, item["id"], score_of(item)))
            position += 1
        return lines
    if command == "STATS":
        if not arity(tokens, 1):
            return ["ERR SYNTAX"]
        return [format_stats(build_stats(store))]
    return ["ERR SYNTAX"]


def run(stream):
    store = Store()
    history = History()
    for raw_line in stream:
        tokens = split_line(raw_line)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT" and len(tokens) == 1:
            break
        for output in dispatch(tokens, store, history):
            print(output)


if __name__ == "__main__":
    run(sys.stdin)
