import sys

from analytics import cmd_outliers, cmd_report, cmd_stats
from history import History
from mutations import apply_add, apply_delete, apply_undo, apply_update
from parser import arity_ok, command_name, is_identifier, is_metric, normalize_metric
from parser import parse_int, tokenize
from query import cmd_list, cmd_rank
from store import Store


def dispatch(store, history, tokens):
    command = command_name(tokens[0])
    if command == "ADD":
        if not arity_ok(tokens, 4):
            return ["ERR SYNTAX"]
        if not is_identifier(tokens[1]):
            return ["ERR ID"]
        if not is_metric(tokens[2]):
            return ["ERR METRIC"]
        value = parse_int(tokens[3])
        if value is None:
            return ["ERR VALUE"]
        metric = normalize_metric(tokens[2])
        return [apply_add(store, history, tokens[1], metric, value)]
    if command == "UPDATE":
        if not arity_ok(tokens, 3):
            return ["ERR SYNTAX"]
        if not is_identifier(tokens[1]):
            return ["ERR ID"]
        value = parse_int(tokens[2])
        if value is None:
            return ["ERR VALUE"]
        return [apply_update(store, history, tokens[1], value)]
    if command == "DEL":
        if not arity_ok(tokens, 2):
            return ["ERR SYNTAX"]
        if not is_identifier(tokens[1]):
            return ["ERR ID"]
        return [apply_delete(store, history, tokens[1])]
    if command == "UNDO":
        if not arity_ok(tokens, 1):
            return ["ERR SYNTAX"]
        return [apply_undo(store, history)]
    if command == "LIST":
        if not arity_ok(tokens, 2):
            return ["ERR SYNTAX"]
        if not is_metric(tokens[1]):
            return ["ERR METRIC"]
        return cmd_list(store, normalize_metric(tokens[1]))
    if command == "STATS":
        if not arity_ok(tokens, 2):
            return ["ERR SYNTAX"]
        if not is_metric(tokens[1]):
            return ["ERR METRIC"]
        return cmd_stats(store, normalize_metric(tokens[1]))
    if command == "RANK":
        if not arity_ok(tokens, 3):
            return ["ERR SYNTAX"]
        if not is_metric(tokens[1]):
            return ["ERR METRIC"]
        count = parse_int(tokens[2], 0, 1000)
        if count is None:
            return ["ERR ARG"]
        return cmd_rank(store, normalize_metric(tokens[1]), count)
    if command == "OUTLIERS":
        if not arity_ok(tokens, 3):
            return ["ERR SYNTAX"]
        if not is_metric(tokens[1]):
            return ["ERR METRIC"]
        factor = parse_int(tokens[2], 0, 100)
        if factor is None:
            return ["ERR ARG"]
        return cmd_outliers(store, normalize_metric(tokens[1]), factor)
    if command == "REPORT":
        if not arity_ok(tokens, 1):
            return ["ERR SYNTAX"]
        return cmd_report(store)
    return ["ERR COMMAND"]


def main():
    store = Store()
    history = History()
    for raw_line in sys.stdin:
        tokens = tokenize(raw_line)
        if not tokens:
            continue
        if command_name(tokens[0]) == "QUIT":
            break
        lines = dispatch(store, history, tokens)
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
