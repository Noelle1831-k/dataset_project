"""Command router and stdin to stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser as px
import query
import ranking
import store as st


def dispatch(store, hist, tokens):
    name = tokens[0].upper()
    if name == "CONFIG":
        return mutations.cmd_config(store, hist, tokens)
    if name == "ADD":
        return mutations.cmd_add(store, hist, tokens)
    if name == "UPDATE":
        return mutations.cmd_update(store, hist, tokens)
    if name == "DEL":
        return mutations.cmd_del(store, hist, tokens)
    if name == "UNDO":
        return history.cmd_undo(store, hist, tokens)
    if name == "BUILD":
        return ranking.cmd_build(store, tokens)
    if name == "LIST":
        return query.cmd_list(store, tokens)
    if name == "STATS":
        return analytics.cmd_stats(store, tokens)
    return ["ERR CMD"]


def run(lines):
    store = st.new_store()
    hist = history.new_history()
    out = []
    for raw in lines:
        tokens = px.tokenize(raw)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        out.extend(dispatch(store, hist, tokens))
    return out


def main():
    data = sys.stdin.read()
    lines = data.splitlines()
    for line in run(lines):
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
