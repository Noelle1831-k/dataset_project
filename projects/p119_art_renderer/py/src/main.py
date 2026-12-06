"""stdin -> stdout command dispatch loop for the ArtRenderer engine."""

import sys

from analytics import handle_stats
from history import handle_undo
from mutations import handle_create, handle_del, handle_filter, handle_palette, handle_set
from parser import tokenize
from ranking import handle_rank
from store import Store

COMMANDS = {
    "CREATE": handle_create,
    "SET": handle_set,
    "FILTER": handle_filter,
    "PALETTE": handle_palette,
    "STATS": handle_stats,
    "RANK": handle_rank,
    "UNDO": handle_undo,
    "DEL": handle_del,
}


def dispatch(store, tokens):
    if not tokens:
        return []
    name = tokens[0].upper()
    handler = COMMANDS.get(name)
    if handler is None:
        return ["ERR UNKNOWN_CMD"]
    return handler(store, tokens[1:])


def normalize(result):
    if isinstance(result, list):
        return result
    if result is None:
        return []
    return [result]


def run(stream, out):
    store = Store()
    for raw in stream:
        tokens = tokenize(raw.rstrip("\r\n"))
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        for line in normalize(dispatch(store, tokens)):
            out.write(line + "\n")
    return 0


def main(argv):
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
