"""Command router and stdin to stdout execution loop."""

import sys

import analytics
import history
import mutations
import query
import ranking
from parser import tokenize
from store import new_state

MUTATING = ("EVENT", "INVITE", "RSVP", "UNDO")


def dispatch(state, line):
    parts = tokenize(line)
    if len(parts) == 0:
        return []
    command = parts[0]
    if command == "EVENT":
        return [mutations.handle_event(state, parts)]
    if command == "INVITE":
        return [mutations.handle_invite(state, parts)]
    if command == "RSVP":
        return [mutations.handle_rsvp(state, parts)]
    if command == "UNDO":
        return [history.handle_undo(state, parts)]
    if command == "LIST":
        return query.handle_list(state, parts)
    if command == "RANK":
        return ranking.handle_rank(state, parts)
    if command == "STATS":
        return analytics.handle_stats(state, parts)
    if command == "CAL":
        return analytics.handle_cal(state, parts)
    return ["ERR UNKNOWN_CMD"]


def is_blank(line):
    for ch in line:
        if ch != " " and ch != "\t" and ch != "\r":
            return False
    return True


def run(lines, state):
    out = []
    for raw in lines:
        if is_blank(raw):
            continue
        parts = tokenize(raw)
        if parts[0] == "QUIT":
            break
        rows = dispatch(state, raw)
        for row in rows:
            out.append(row)
    return out


def main(argv):
    data = sys.stdin.read()
    state = new_state()
    out = run(data.split("\n"), state)
    for row in out:
        print(row)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
