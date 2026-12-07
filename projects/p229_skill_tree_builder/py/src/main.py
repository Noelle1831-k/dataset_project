"""Command dispatcher and stdin/stdout loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from parser import split_line, parse_range, valid_name
from store import new_store, reset_store, remaining_points, find_node
from mutations import add_node, update_node, remove_node, learn_node
from history import undo
from query import execute
from analytics import report


def parse_node_add(state, args):
    if len(args) != 7:
        return "ARGS"
    node_id = parse_range(args[2], 1, 1000000000)
    name = args[3]
    cost = parse_range(args[4], 0, 1000000)
    power = parse_range(args[5], 0, 1000000)
    prereq = parse_range(args[6], 0, 1000000000)
    if node_id is None or cost is None or power is None or prereq is None:
        return "ARGS"
    if not valid_name(name):
        return "ARGS"
    error = add_node(state, node_id, name, cost, power, prereq)
    if error is not None:
        return error
    print("OK ADD {}".format(node_id))
    return None


def handle_node(state, args):
    if len(args) < 2:
        return "ARGS"
    operation = args[1]
    if operation == "ADD":
        return parse_node_add(state, args)
    if operation == "UPDATE":
        if len(args) != 5:
            return "ARGS"
        node_id = parse_range(args[2], 1, 1000000000)
        cost = parse_range(args[3], 0, 1000000)
        update_power = parse_range(args[4], 0, 1000000)
        if node_id is None or cost is None or update_power is None:
            return "ARGS"
        error = update_node(state, node_id, cost, update_power)
        if error is not None:
            return error
        print("OK UPDATE {}".format(node_id))
        return None
    if operation == "REMOVE":
        if len(args) != 3:
            return "ARGS"
        node_id = parse_range(args[2], 1, 1000000000)
        if node_id is None:
            return "ARGS"
        error = remove_node(state, node_id)
        if error is not None:
            return error
        print("OK REMOVE {}".format(node_id))
        return None
    return "CMD"


def process(state, tokens):
    if len(tokens) == 0:
        return False, None
    command = tokens[0]
    if command == "QUIT":
        if len(tokens) != 1:
            return False, "ARGS"
        return True, None
    if command == "INIT":
        if state["initialized"]:
            return False, "STATE"
        if len(tokens) != 3:
            return False, "ARGS"
        points = parse_range(tokens[2], 0, 1000000000)
        if points is None or not valid_name(tokens[1]):
            return False, "ARGS"
        reset_store(state, tokens[1], points)
        print("OK INIT {} {}".format(tokens[1], points))
        return False, None
    if not state["initialized"]:
        return False, "NO_INIT"
    if command == "NODE":
        return False, handle_node(state, tokens)
    if command == "LEARN":
        if len(tokens) != 2:
            return False, "ARGS"
        node_id = parse_range(tokens[1], 1, 1000000000)
        if node_id is None:
            return False, "ARGS"
        error = learn_node(state, node_id)
        if error is not None:
            return False, error
        node = find_node(state, node_id)
        print("OK LEARN {} {}".format(node_id, remaining_points(state)))
        return False, None
    if command == "UNDO":
        if len(tokens) != 1:
            return False, "ARGS"
        kind, node_id = undo(state)
        if kind == "HISTORY":
            return False, "HISTORY"
        print("OK UNDO {} {}".format(kind, node_id))
        return False, None
    if command == "QUERY":
        error, lines = execute(state, tokens[1:])
        if error is not None:
            return False, error
        for line in lines:
            print(line)
        return False, None
    if command == "STATS":
        if len(tokens) != 1:
            return False, "ARGS"
        print(report(state))
        return False, None
    return False, "CMD"


def main():
    state = new_store()
    for raw in sys.stdin:
        tokens = split_line(raw)
        stop, error = process(state, tokens)
        if error is not None:
            print("ERR " + error)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
