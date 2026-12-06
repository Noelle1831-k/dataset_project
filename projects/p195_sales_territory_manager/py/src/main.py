"""Command router and stdin to stdout execution loop."""

import os
import sys

_HERE = os.path.dirname(os.path.abspath(__file__))
if _HERE not in sys.path:
    sys.path.insert(0, _HERE)

import analytics
import history
import mutations
import parser
import query
import ranking
import store as store_mod

STATE_CHANGING = (
    "ADD_REP",
    "ADD_TERR",
    "ASSIGN",
    "RECORD",
    "UNASSIGN",
    "SET_ACTIVE",
    "DEL_REP",
)


def do_undo(state, hist, rest):
    """Handle UNDO [k] against the snapshot stack."""
    tokens = parser.tokenize(rest)
    if len(tokens) > 1:
        return ["ERR ARGS"]
    count = 1
    if len(tokens) == 1:
        count = parser.parse_non_negative(tokens[0])
        if count is None:
            return ["ERR ARGS"]
        if count < 1:
            return ["ERR DOMAIN"]
    replayed = hist.undo(state, count)
    if replayed is None:
        return ["ERR NOHIST"]
    return ["OK UNDO " + str(replayed)]


def dispatch(state, hist, cmd, rest):
    """Route one command name to its handler; returns output lines or None on QUIT."""
    if cmd == "ADD_REP":
        return mutations.cmd_add_rep(state, hist, rest)
    if cmd == "ADD_TERR":
        return mutations.cmd_add_terr(state, hist, rest)
    if cmd == "ASSIGN":
        return mutations.cmd_assign(state, hist, rest)
    if cmd == "RECORD":
        return mutations.cmd_record(state, hist, rest)
    if cmd == "UNASSIGN":
        return mutations.cmd_unassign(state, hist, rest)
    if cmd == "SET_ACTIVE":
        return mutations.cmd_set_active(state, hist, rest)
    if cmd == "DEL_REP":
        return mutations.cmd_del_rep(state, hist, rest)
    if cmd == "QUERY":
        return query.cmd_query(state, rest)
    if cmd == "RANK":
        return ranking.cmd_rank(state, rest)
    if cmd == "STATS":
        return analytics.cmd_stats(state, rest)
    if cmd == "UNDO":
        return do_undo(state, hist, rest)
    if cmd == "QUIT":
        return None
    return ["ERR SYNTAX"]


def run_stream(stream):
    """Consume the protocol from a line iterable and collect all output lines."""
    state = store_mod.Store()
    hist = history.History()
    out = []
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        cmd, rest = parser.head_and_rest(line)
        name = cmd.upper()
        result = dispatch(state, hist, name, rest)
        if result is None:
            break
        for ln in result:
            out.append(ln)
    return out


def main():
    """Entry point: print every produced line and exit zero."""
    for ln in run_stream(sys.stdin):
        print(ln)
    return 0


if __name__ == "__main__":
    main()
