"""ShapeTransformer stdin-to-stdout command router."""

import sys
import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(state, toks):
    """Route one tokenized command and keep errors local to that line."""
    command = toks[0]
    if command == "CANVAS":
        return mutations.cmd_canvas(state, toks)
    if command == "DEF":
        return mutations.cmd_def(state, toks)
    if command == "APPLY":
        return mutations.cmd_apply(state, toks)
    if command == "DELETE":
        return mutations.cmd_delete(state, toks)
    if command == "UNDO":
        return history.cmd_undo(state, toks)
    if command == "QUERY":
        return query.dispatch_query(state, toks)
    if command == "REPORT":
        if len(toks) < 2:
            print("ERR SYNTAX")
            return False
        if toks[1] == "STATS":
            return analytics.cmd_stats(state, toks)
        if toks[1] == "RANK":
            return ranking.cmd_rank(state, toks)
        print("ERR SYNTAX")
        return False
    print("ERR SYNTAX")
    return False


def run(data):
    """Execute complete input text and return a process-style status code."""
    state = store.new_state(1000, 1000)
    for raw_line in data.splitlines():
        line = raw_line.strip()
        if not line:
            continue
        toks = parser.tokenize(line)
        if len(toks) == 0:
            continue
        if toks[0] == "QUIT":
            break
        dispatch(state, toks)
    return 0


def main():
    """Read all standard input once and emit line-oriented responses."""
    data = sys.stdin.read()
    return run(data)


if __name__ == "__main__":
    sys.exit(main())
