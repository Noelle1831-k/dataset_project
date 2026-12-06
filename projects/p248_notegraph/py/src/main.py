"""NoteGraph CLI: stdin line protocol router and execution loop."""

import sys

from analytics import stats_line
from history import History
from mutations import create_edge, create_node, delete_edge, delete_node
from parser import parse_int, tokenize, valid_id
from query import format_path
from ranking import top_nodes
from store import Graph


def handle(graph, history, tokens):
    cmd = tokens[0].upper()
    args = tokens[1:]
    if cmd == "NODE":
        return create_node(graph, history, args)
    if cmd == "EDGE":
        return create_edge(graph, history, args)
    if cmd == "DELNODE":
        return delete_node(graph, history, args)
    if cmd == "DELEDGE":
        return delete_edge(graph, history, args)
    if cmd == "PATH":
        if len(args) != 2:
            return ["ERR BAD_ARG"]
        if not valid_id(args[0]) or not valid_id(args[1]):
            return ["ERR BAD_ARG"]
        return format_path(graph, args[0], args[1])
    if cmd == "TOP":
        if len(args) != 1:
            return ["ERR BAD_ARG"]
        limit = parse_int(args[0])
        if limit is None:
            return ["ERR BAD_ARG"]
        return top_nodes(graph, limit)
    if cmd == "STATS":
        if len(args) != 0:
            return ["ERR BAD_ARG"]
        return [stats_line(graph)]
    if cmd == "UNDO":
        if len(args) != 0:
            return ["ERR BAD_ARG"]
        return [history.undo(graph)]
    return ["ERR UNKNOWN_CMD"]


def run_stream(lines, emit):
    graph = Graph()
    history = History()
    for line in lines:
        tokens = tokenize(line)
        if len(tokens) == 0:
            continue
        if tokens[0].upper() == "QUIT":
            break
        for out_line in handle(graph, history, tokens):
            emit(out_line)


def main():
    lines = sys.stdin.read().splitlines()
    run_stream(lines, lambda text: print(text))
    return 0


if __name__ == "__main__":
    sys.exit(main())
