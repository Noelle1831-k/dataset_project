"""Stdin to stdout command router for BudgetOptimizerLite Plus."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def handle(st, toks):
    """Dispatch one token list and return the lines to print."""
    cmd = toks[0].upper()
    if cmd == "ADD":
        err = mutations.do_add(st, toks)
        return ["ERR " + err] if err else ["OK ADD " + toks[1]]
    if cmd == "UPDATE":
        err = mutations.do_update(st, toks)
        return ["ERR " + err] if err else ["OK UPDATE " + toks[1]]
    if cmd == "DEL":
        err = mutations.do_del(st, toks)
        return ["ERR " + err] if err else ["OK DEL " + toks[1]]
    if cmd == "LIMIT":
        err = mutations.do_limit(st, toks)
        return ["ERR " + err] if err else ["OK LIMIT " + toks[1]]
    if cmd == "UNDO":
        if len(toks) != 2:
            return ["ERR E_ARG"]
        steps = parser.parse_int(toks[1])
        if steps is None or steps < 1 or steps > 100000:
            return ["ERR E_ARG"]
        return ["OK UNDO %d" % history.undo(st, steps)]
    if cmd == "LIST":
        err, lines = query.run_list(st, toks)
        return ["ERR " + err] if err else lines
    if cmd == "RANK":
        err, lines = ranking.run_rank(st, toks)
        return ["ERR " + err] if err else lines
    if cmd == "REPORT":
        if len(toks) != 1:
            return ["ERR E_ARG"]
        return analytics.report_lines(st)
    return ["ERR E_CMD"]


def run(text):
    st = store.Store()
    for raw in text.splitlines():
        line = raw.strip()
        if line == "":
            continue
        toks = parser.tokenize(line)
        if toks[0].upper() == "QUIT":
            break
        out = handle(st, toks)
        for row in out:
            print(row)


def main():
    run(sys.stdin.read())
    return 0


if __name__ == "__main__":
    sys.exit(main())
