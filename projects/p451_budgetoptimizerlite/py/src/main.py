"""BudgetOptimizerLite CLI entry point: stdin line protocol dispatcher."""

import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def build_state():
    return store.Store()


def route(st, tokens):
    """Return a list of output lines for one command."""
    cmd = tokens[0].upper()
    if cmd == "ADD":
        return [mutations.add_entry(st, tokens)]
    if cmd == "SET":
        return [mutations.set_field(st, tokens)]
    if cmd == "DEL":
        return [mutations.del_entry(st, tokens)]
    if cmd == "UNDO":
        return [history.undo(st, tokens)]
    if cmd == "LIST":
        return query.list_entries(st, tokens)
    if cmd == "RANK":
        return ranking.rank(st, tokens)
    if cmd == "STATS":
        return analytics.stats(st, tokens)
    return ["ERR SYNTAX"]


def run(lines, out):
    st = build_state()
    for raw in lines:
        line = raw.rstrip("\n")
        if parser.is_blank(line):
            continue
        if parser.is_comment(line):
            continue
        tokens = parser.tokenize(line)
        head = tokens[0].upper()
        if head == "QUIT" or head == "EOF":
            break
        for row in route(st, tokens):
            out.append(row)
    return 0


def main(argv):
    data = sys.stdin.read()
    out = []
    code = run(data.split("\n"), out)
    if out:
        sys.stdout.write("\n".join(out) + "\n")
    return code


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
