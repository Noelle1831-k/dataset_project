"""Command router and stdin -> stdout execution loop."""

import sys
import store
import mutations
import history
import query
import ranking
import analytics
from parser import tokenize


def handle_state(state, args):
    if not state["active"]:
        return ["ERR STATE"]
    if len(args) != 0:
        return ["ERR STATE_ARGS"]
    return [
        "OK STATE home=%d away=%d tick=%d events=%d undone=%d period=%d"
        % (
            store.team_score(state, store.HOME),
            store.team_score(state, store.AWAY),
            state["tick"],
            len(state["events"]),
            state["undone"],
            state["period"],
        )
    ]


def dispatch(state, tokens):
    verb = tokens[0].upper()
    rest = tokens[1:]
    if verb == "INIT":
        return mutations.handle_init(state, rest)
    if verb == "TEAM":
        return mutations.handle_team(state, rest)
    if verb == "SCORE":
        return mutations.handle_score(state, rest)
    if verb == "UNDO":
        return history.handle_undo(state, rest)
    if verb == "QUERY":
        return query.handle_query(state, tokens)
    if verb == "RANK":
        return ranking.handle_rank(state, rest)
    if verb == "STATS":
        return analytics.handle_stats(state, rest)
    if verb == "STATE":
        return handle_state(state, rest)
    return ["ERR CMD"]


def run_stream(source):
    state = store.new_state()
    for line in source:
        tokens = tokenize(line)
        if len(tokens) == 0:
            continue
        if tokens[0].upper() == "QUIT":
            return
        for out in dispatch(state, tokens):
            sys.stdout.write(out + "\n")


def main():
    run_stream(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
