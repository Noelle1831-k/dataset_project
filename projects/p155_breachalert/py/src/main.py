"""BreachAlert command router and stdin/stdout execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from parser import (parse_id, parse_sev, parse_risk, parse_state,
                    parse_asset, parse_filter_state, parse_int, tokenize)
from store import Store
from history import History
from mutations import do_add, do_update, do_delete
from query import cmd_query, cmd_scan, cmd_alerts
from ranking import cmd_top
from analytics import cmd_stats


def _fail(code):
    return [code]


def handle(tokens, store, history):
    cmd = tokens[0]
    if cmd == "ADD":
        if len(tokens) != 6:
            return _fail("ERR SYNTAX")
        iid, err = parse_id(tokens[1])
        if err is not None:
            return _fail(err)
        sev, err = parse_sev(tokens[2])
        if err is not None:
            return _fail(err)
        risk, err = parse_risk(tokens[3])
        if err is not None:
            return _fail(err)
        asset, err = parse_asset(tokens[4])
        if err is not None:
            return _fail(err)
        state, err = parse_state(tokens[5])
        if err is not None:
            return _fail(err)
        return [do_add(store, history, iid, sev, risk, asset, state)]
    if cmd == "UPDATE":
        if len(tokens) != 5:
            return _fail("ERR SYNTAX")
        iid, err = parse_id(tokens[1])
        if err is not None:
            return _fail(err)
        sev, err = parse_sev(tokens[2])
        if err is not None:
            return _fail(err)
        risk, err = parse_risk(tokens[3])
        if err is not None:
            return _fail(err)
        state, err = parse_state(tokens[4])
        if err is not None:
            return _fail(err)
        return [do_update(store, history, iid, sev, risk, state)]
    if cmd == "DEL":
        if len(tokens) != 2:
            return _fail("ERR SYNTAX")
        iid, err = parse_id(tokens[1])
        if err is not None:
            return _fail(err)
        return [do_delete(store, history, iid)]
    if cmd == "QUERY":
        if len(tokens) != 3:
            return _fail("ERR SYNTAX")
        state, err = parse_filter_state(tokens[1])
        if err is not None:
            return _fail(err)
        low, err = parse_risk(tokens[2])
        if err is not None:
            return _fail(err)
        return cmd_query(store, state, low)
    if cmd == "SCAN":
        if len(tokens) != 3:
            return _fail("ERR SYNTAX")
        asset, err = parse_asset(tokens[1])
        if err is not None:
            return _fail(err)
        low, err = parse_risk(tokens[2])
        if err is not None:
            return _fail(err)
        return cmd_scan(store, asset, low)
    if cmd == "TOP":
        if len(tokens) != 2:
            return _fail("ERR SYNTAX")
        k = parse_int(tokens[1])
        if k is None:
            return _fail("ERR ARG")
        if k < 0 or k > 1000000:
            return _fail("ERR RANGE")
        return cmd_top(store, k)
    if cmd == "STATS":
        if len(tokens) != 1:
            return _fail("ERR SYNTAX")
        return cmd_stats(store)
    if cmd == "ALERTS":
        if len(tokens) != 1:
            return _fail("ERR SYNTAX")
        return cmd_alerts(store)
    if cmd == "UNDO":
        if len(tokens) != 1:
            return _fail("ERR SYNTAX")
        return [history.undo(store)]
    return _fail("ERR SYNTAX")


def main():
    store = Store()
    history = History()
    for raw in sys.stdin:
        line = raw.strip()
        if line == "":
            continue
        tokens = tokenize(line)
        if tokens[0] == "QUIT":
            break
        for out in handle(tokens, store, history):
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
