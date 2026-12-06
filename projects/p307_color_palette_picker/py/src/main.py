"""Command router and stdin -> stdout execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from parser import parse_hex, parse_int, tokenize, is_identifier
from store import Store
from history import History
from mutations import add_photo, drop_photo, extract_palette
from query import palette_query, match_query
from analytics import SCHEMES, harmony_colors, harmony_lines, stats_line
import mutations


def guard_id(tokens):
    if len(tokens) < 2:
        return None
    return tokens[1] if is_identifier(tokens[1]) else None


def cmd_photo(store, history, tokens):
    if len(tokens) < 3:
        return ["ERR ARG"]
    pid = guard_id(tokens)
    if pid is None:
        return ["ERR ID"]
    count = parse_int(tokens[2], 1, 64)
    if count is None:
        return ["ERR RANGE"]
    if len(tokens) != 3 + count:
        return ["ERR ARG"]
    colors = []
    for index in range(3, len(tokens)):
        color = parse_hex(tokens[index])
        if color is None:
            return ["ERR HEX"]
        colors.append(color)
    return add_photo(store, history, pid, colors)


def cmd_extract(store, history, tokens):
    if len(tokens) != 3:
        return ["ERR ARG"]
    pid = guard_id(tokens)
    if pid is None:
        return ["ERR ID"]
    limit = parse_int(tokens[2], 1, 8)
    if limit is None:
        return ["ERR RANGE"]
    return extract_palette(store, history, pid, limit)


def cmd_palette(store, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    pid = guard_id(tokens)
    if pid is None:
        return ["ERR ID"]
    return palette_query(store, pid)


def cmd_match(store, tokens):
    if len(tokens) != 3:
        return ["ERR ARG"]
    pid = guard_id(tokens)
    if pid is None:
        return ["ERR ID"]
    color = parse_hex(tokens[2])
    if color is None:
        return ["ERR HEX"]
    return match_query(store, pid, color)


def cmd_harmony(store, tokens):
    if len(tokens) != 3:
        return ["ERR ARG"]
    pid = guard_id(tokens)
    if pid is None:
        return ["ERR ID"]
    scheme = tokens[2].lower()
    if scheme not in SCHEMES:
        return ["ERR SCHEME"]
    record = store.get(pid)
    if record is None:
        return ["ERR MISSING"]
    if record.palette is None or len(record.palette) == 0:
        return ["ERR NOPALETTE"]
    base = (record.palette[0][0], record.palette[0][1], record.palette[0][2])
    return harmony_lines(scheme, harmony_colors(scheme, base))


def cmd_undo(store, history, tokens):
    if len(tokens) != 1:
        return ["ERR ARG"]
    if not history.rollback(store):
        return ["ERR NO_UNDO"]
    return ["OK UNDO"]


def cmd_stats(store, tokens):
    if len(tokens) != 1:
        return ["ERR ARG"]
    return [stats_line(store)]


def dispatch(store, history, tokens):
    verb = tokens[0].upper()
    if verb == "PHOTO":
        return cmd_photo(store, history, tokens)
    if verb == "DROP":
        if len(tokens) != 2:
            return ["ERR ARG"]
        pid = guard_id(tokens)
        if pid is None:
            return ["ERR ID"]
        return drop_photo(store, history, pid)
    if verb == "EXTRACT":
        return cmd_extract(store, history, tokens)
    if verb == "PALETTE":
        return cmd_palette(store, tokens)
    if verb == "MATCH":
        return cmd_match(store, tokens)
    if verb == "HARMONY":
        return cmd_harmony(store, tokens)
    if verb == "UNDO":
        return cmd_undo(store, history, tokens)
    if verb == "STATS":
        return cmd_stats(store, tokens)
    return ["ERR CMD"]


def main():
    store = Store()
    history = History()
    buffer = sys.stdin.read()
    for raw in buffer.splitlines():
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        for line in dispatch(store, history, tokens):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
