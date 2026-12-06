"""FunMatch CLI entry point: stdin -> stdout command dispatch loop."""

import sys

import parser
import store
from analytics import handle_stats
from mutations import handle_create, handle_flip, handle_remove, handle_undo
from query import handle_list
from ranking import handle_rank

COMMANDS = {
    "CREATE": handle_create,
    "FLIP": handle_flip,
    "UNDO": handle_undo,
    "STATS": handle_stats,
    "LIST": handle_list,
    "RANK": handle_rank,
    "REMOVE": handle_remove,
}


def run(stream):
    """Consume commands until EOF or QUIT; malformed lines never abort."""
    store_map = {}
    for raw in stream:
        tokens = parser.tokenize(raw.strip())
        if len(tokens) == 0:
            continue
        command, args = parser.split_command(tokens)
        if command == "QUIT":
            break
        handler = COMMANDS.get(command)
        if handler is None:
            print("ERR UNKNOWN")
            continue
        for line in handler(store_map, args):
            print(line)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
