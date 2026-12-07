import sys

from analytics import format_stats
from history import History, undo_last
from mutations import apply_mutation
from parser import parse_int, tokenize
from query import blend_color, format_listing
from ranking import format_top
from store import Store


MUTATIONS = ("ADD", "SET", "DEL")


def execute(store, history, tokens):
    command = tokens[0]
    if command in MUTATIONS:
        snapshot = store.clone()
        reply = apply_mutation(store, tokens)
        if reply.startswith("OK "):
            history.push(snapshot)
        return [reply]
    if command == "UNDO":
        if len(tokens) != 1:
            raise ValueError("ARGS")
        return [undo_last(store, history)]
    if command == "BLEND":
        if len(tokens) != 2:
            raise ValueError("ARGS")
        pos = parse_int(tokens[1], 0, 1000)
        color = blend_color(store, pos)
        if color is None:
            return ["ERR EMPTY"]
        return ["OK BLEND %d %d %d %d" % color]
    if command == "LIST":
        if len(tokens) != 1:
            raise ValueError("ARGS")
        return format_listing(store)
    if command == "TOP":
        if len(tokens) != 2:
            raise ValueError("ARGS")
        count = parse_int(tokens[1], 1, 50)
        return format_top(store, count)
    if command == "STATS":
        if len(tokens) != 1:
            raise ValueError("ARGS")
        return [format_stats(store)]
    return ["ERR CMD"]


def main():
    store = Store()
    history = History()
    for raw_line in sys.stdin:
        tokens = tokenize(raw_line)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                break
            print("ERR ARGS")
            continue
        try:
            lines = execute(store, history, tokens)
        except ValueError as error:
            lines = ["ERR " + str(error)]
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
