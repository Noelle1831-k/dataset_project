"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(tokens, st, hist):
    name = tokens[0].upper()
    if name == "ADD":
        return mutations.cmd_add(tokens, st, hist)
    if name == "UPDATE":
        return mutations.cmd_update(tokens, st, hist)
    if name == "REMOVE":
        return mutations.cmd_remove(tokens, st, hist)
    if name == "QUARANTINE":
        return mutations.cmd_quarantine(tokens, st, hist)
    if name == "SCAN":
        return query.cmd_scan(tokens, st)
    if name == "LIST":
        return query.cmd_list(tokens, st)
    if name == "TOP":
        return ranking.cmd_top(tokens, st)
    if name == "STATS":
        return analytics.cmd_stats(tokens, st)
    if name == "UNDO":
        return history.apply_undo(st, hist)
    return parser.error_line("UNKNOWN_CMD")


def run(stream):
    st = store.Store()
    hist = history.History()
    output = []
    for line in stream:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        for row in dispatch(tokens, st, hist):
            output.append(row)
    return output


def main():
    for row in run(sys.stdin):
        print(row)


if __name__ == "__main__":
    main()
