"""Command router and stdin-to-stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking


def dispatch(sessions, tokens):
    name = tokens[0]
    if name == "OPEN":
        return mutations.cmd_open(sessions, tokens)
    if name == "FRAME":
        return mutations.cmd_frame(sessions, tokens)
    if name == "REC":
        return mutations.cmd_rec(sessions, tokens)
    if name == "DEL":
        return mutations.cmd_del(sessions, tokens)
    if name == "LIST":
        return query.cmd_list(sessions, tokens)
    if name == "RANK":
        return ranking.cmd_rank(sessions, tokens)
    if name == "STATS":
        return analytics.cmd_stats(sessions, tokens)
    if name == "HOT":
        return analytics.cmd_hot(sessions, tokens)
    if name == "UNDO":
        return history.cmd_undo(sessions, tokens)
    return ["ERR BAD_CMD"]


def run_stream(lines, out):
    sessions = {}
    for raw in lines:
        if parser.is_blank(raw):
            continue
        tokens = parser.tokenize(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        for line in dispatch(sessions, tokens):
            out.append(line)


def main():
    raw = sys.stdin.read()
    lines = raw.split("\n")
    out = []
    run_stream(lines, out)
    if len(out) > 0:
        sys.stdout.write("\n".join(out) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
