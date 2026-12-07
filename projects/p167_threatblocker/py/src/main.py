"""Command router and stdin-to-stdout execution loop."""

import sys

from parser import split_tokens, parse_positive
from store import Store
from mutations import add_rule, update_rule, delete_rule, toggle_rule
from history import undo
from query import list_rules, scan
from ranking import top_rules
from analytics import stats


def dispatch(store, line):
    tokens = split_tokens(line)
    if not tokens:
        return None
    head = tokens[0].upper()
    args = tokens[1:]
    if head == "ADDRULE":
        return add_rule(store, args)
    if head == "UPD":
        return update_rule(store, args)
    if head == "DEL":
        return delete_rule(store, args)
    if head == "TOG":
        return toggle_rule(store, args)
    if head == "SCAN":
        body = line.strip()
        return scan(store, body[len(tokens[0]):].strip())
    if head == "LIST":
        if args:
            return "ERR ARGS"
        return list_rules(store)
    if head == "TOP":
        if len(args) != 1:
            return "ERR ARGS"
        return top_rules(store, parse_positive(args[0]))
    if head == "STATS":
        if args:
            return "ERR ARGS"
        return stats(store)
    if head == "UNDO":
        if args:
            return "ERR ARGS"
        return undo(store)
    return "ERR UNKNOWN"


def run(lines):
    store = Store()
    out = []
    for line in lines:
        stripped = line.strip()
        if not stripped:
            continue
        if stripped.upper() == "QUIT":
            break
        result = dispatch(store, line)
        if result is not None:
            out.append(result)
    return out


def main():
    data = sys.stdin.read()
    lines = data.split("\n")
    for answer in run(lines):
        print(answer)


if __name__ == "__main__":
    main()
