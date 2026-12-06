"""stdin -> stdout dispatcher for the deterministic dice tower engine."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store as store_mod

INIT_REQUIRED = ("CONFIG", "DROP", "UNDO", "QUERY", "LIST", "RANK", "STATS", "STATE")


def start_state():
    state = store_mod.make_store(6, 2, 3, 1)
    return state


def dispatch(state, tokens):
    name = tokens[0].upper()
    if name == "INIT":
        return mutations.cmd_init(state, parser.parse_args(tokens, 4))
    if name in INIT_REQUIRED and not state["inited"]:
        return ["ERR NOT_INIT"]
    if name == "CONFIG":
        return mutations.cmd_config(state, parser.parse_args(tokens, 3))
    if name == "DROP":
        return mutations.cmd_drop(state, tokens)
    if name == "UNDO":
        snapshot = history.undo(state)
        if snapshot is None:
            return ["ERR HISTORY_EMPTY"]
        return ["OK UNDO %s %d" % (snapshot["kind"], snapshot["ref"])]
    if name == "QUERY":
        return query.cmd_query(state, tokens)
    if name == "LIST":
        return query.cmd_list(state, tokens)
    if name == "RANK":
        return ranking.cmd_rank(state, tokens)
    if name == "STATS":
        if len(tokens) != 1:
            return ["ERR BAD_ARGS"]
        return analytics.cmd_stats(state)
    if name == "STATE":
        if len(tokens) != 1:
            return ["ERR BAD_ARGS"]
        return analytics.cmd_state(state)
    return ["ERR UNKNOWN_CMD"]


def run(lines, state):
    out = []
    for raw in lines:
        line = raw.strip()
        if line == "":
            continue
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        command = tokens[0].upper()
        if command == "QUIT":
            break
        for reply in dispatch(state, tokens):
            out.append(reply)
    return out


def main():
    state = start_state()
    lines = sys.stdin.read().splitlines()
    for reply in run(lines, state):
        print(reply)


if __name__ == "__main__":
    main()
