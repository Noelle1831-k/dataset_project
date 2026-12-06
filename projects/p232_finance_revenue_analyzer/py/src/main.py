"""Command router and stdin/stdout execution loop for the analyzer."""

import sys

from analytics import stats_lines
from history import undo
from mutations import apply_book, apply_source, apply_target, apply_unbook
from parser import command_of, tokenize
from query import filter_by_category, list_lines, show_lines
from ranking import top_lines
from store import new_store

SYNTAX = "ERR SYNTAX"


def _mutation(store, tokens, handler, name):
    error = handler(store, tokens[1], tokens[2], tokens[3])
    if error:
        return [error]
    return ["OK %s %s" % (name, tokens[1])]


def dispatch(store, tokens):
    command = command_of(tokens)
    if command == "SOURCE":
        if len(tokens) != 4:
            return [SYNTAX]
        return _mutation(store, tokens, apply_source, "SOURCE")
    if command == "TARGET":
        if len(tokens) != 3:
            return [SYNTAX]
        error = apply_target(store, tokens[1], tokens[2])
        return [error] if error else ["OK TARGET %s" % tokens[1]]
    if command == "BOOK":
        if len(tokens) != 3:
            return [SYNTAX]
        error = apply_book(store, tokens[1], tokens[2])
        return [error] if error else ["OK BOOK %s" % tokens[1]]
    if command == "UNBOOK":
        if len(tokens) != 3:
            return [SYNTAX]
        error = apply_unbook(store, tokens[1], tokens[2])
        return [error] if error else ["OK UNBOOK %s" % tokens[1]]
    if command == "UNDO":
        if len(tokens) != 1:
            return [SYNTAX]
        error, op, sid = undo(store)
        if error:
            return [error]
        return ["OK UNDO %s %s" % (op, sid)]
    if command == "GET":
        if len(tokens) != 2:
            return [SYNTAX]
        return show_lines(store, tokens[1])
    if command == "LIST":
        if len(tokens) > 2:
            return [SYNTAX]
        if len(tokens) == 2:
            return filter_by_category(store, tokens[1])
        return list_lines(store)
    if command == "TOP":
        if len(tokens) != 2:
            return [SYNTAX]
        return top_lines(store, tokens[1])
    if command == "STATS":
        if len(tokens) != 1:
            return [SYNTAX]
        return stats_lines(store)
    return [SYNTAX]


def run(stream):
    """Consume the stream line by line and collect the response lines."""
    store = new_store()
    out = []
    for raw in stream:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if command_of(tokens) == "QUIT":
            if len(tokens) == 1:
                break
            out.append(SYNTAX)
            continue
        for line in dispatch(store, tokens):
            out.append(line)
    return out


def main():
    lines = run(sys.stdin)
    if lines:
        sys.stdout.write("\n".join(lines) + "\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
