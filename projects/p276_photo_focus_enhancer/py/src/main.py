"""stdin-to-stdout command router for the photo focus enhancer."""

import sys

from parser import parse_line, parse_ints
from store import Store
import mutations
import history
import query
import ranking
import analytics


def handle(cmd, args, store):
    if cmd == "LOAD":
        if len(args) != 4:
            return "ERR ARGS"
        values = parse_ints(args[1:], 3)
        if values is None:
            return "ERR INT"
        return mutations.load_image(store, args[0], values[0], values[1], values[2])
    if cmd == "SET":
        if len(args) != 4:
            return "ERR ARGS"
        values = parse_ints(args[1:], 3)
        if values is None:
            return "ERR INT"
        return mutations.set_pixel(store, args[0], values[0], values[1], values[2])
    if cmd == "ENHANCE":
        if len(args) != 3:
            return "ERR ARGS"
        values = parse_ints(args[1:], 2)
        if values is None:
            return "ERR INT"
        return mutations.enhance_image(store, args[0], values[0], values[1])
    if cmd == "UNDO":
        if len(args) != 1:
            return "ERR ARGS"
        return history.undo_last(store, args[0])
    if cmd == "SCAN":
        if len(args) != 3:
            return "ERR ARGS"
        values = parse_ints(args[1:], 2)
        if values is None:
            return "ERR INT"
        return query.scan_range(store, args[0], values[0], values[1])
    if cmd == "STATS":
        if len(args) != 1:
            return "ERR ARGS"
        return analytics.stats_command(store, args[0])
    if cmd == "RANK":
        if len(args) != 1:
            return "ERR ARGS"
        values = parse_ints(args, 1)
        if values is None:
            return "ERR INT"
        return ranking.rank_images(store, values[0])
    return "ERR UNKNOWN"


def run(stream):
    store = Store()
    for raw_line in stream:
        parsed = parse_line(raw_line)
        if parsed is None:
            continue
        cmd, args = parsed
        if cmd == "QUIT":
            break
        print(handle(cmd, args, store))


def main():
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
