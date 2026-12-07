"""CLI dispatcher: reads stdin lines, writes deterministic result lines."""

import sys

import parser
import store as store_mod
import mutations
import history
import query
import ranking
import analytics


def build_store():
    return store_mod.Store()


def dispatch(song, line):
    """Route one non-blank input line to its handler."""
    tokens = parser.tokenize(line)
    if not tokens:
        return []
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "TEMPO":
        return mutations.tempo(song, args)
    elif command == "ADD":
        return mutations.add(song, args)
    elif command == "SET":
        return mutations.set_step(song, args)
    elif command == "DEL":
        return mutations.delete(song, args)
    elif command == "MOVE":
        return mutations.move(song, args)
    elif command == "TRANSPOSE":
        return mutations.transpose(song, args)
    elif command == "UNDO":
        if len(args) != 0:
            return ["ERR ARGS"]
        return history.undo(song)
    elif command == "LIST":
        return query.list_range(song, args)
    elif command == "RANK":
        return ranking.rank(song, args)
    elif command == "STATS":
        return analytics.stats(song, args)
    return ["ERR SYNTAX"]


def run(stream):
    song = build_store()
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        if line.upper() == "QUIT":
            break
        for out in dispatch(song, line):
            print(out)


if __name__ == "__main__":
    run(sys.stdin)
