"""Command dispatcher and stdin/stdout execution loop."""

import sys

from analytics import stat_report
from history import Journal
from mutations import add_flow, delete_flow, update_flow
from parser import tokenize
from query import filter_flows, show_flow
from ranking import top_flows
from store import Store


def dispatch(store, journal, tokens):
    cmd = tokens[0]
    if cmd == "ADD":
        code, flow_id, score = add_flow(store, journal, tokens)
        if code is not None:
            return [code]
        return ["OK ADD %d %d" % (flow_id, score)]
    if cmd == "UPD":
        code, flow_id, score = update_flow(store, journal, tokens)
        if code is not None:
            return [code]
        return ["OK UPD %d %d" % (flow_id, score)]
    if cmd == "DEL":
        code, flow_id, _ = delete_flow(store, journal, tokens)
        if code is not None:
            return [code]
        return ["OK DEL %d" % flow_id]
    if cmd == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        code, op, flow_id, score = journal.undo(store)
        if code is not None:
            return [code]
        return ["OK UNDO %s %d %d" % (op, flow_id, score)]
    if cmd == "SHOW":
        return show_flow(store, tokens)
    if cmd == "TOP":
        return top_flows(store, tokens)
    if cmd == "Q":
        return filter_flows(store, tokens)
    if cmd == "STAT":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        return [stat_report(store)]
    return ["ERR SYNTAX"]


def run(lines, out):
    store = Store()
    journal = Journal()
    for raw in lines:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for line in dispatch(store, journal, tokens):
            out.append(line)
    return out


def main():
    output = run(sys.stdin.read().split("\n"), [])
    for line in output:
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
