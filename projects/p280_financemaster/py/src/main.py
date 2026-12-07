"""Command router and stdin-to-stdout execution loop."""

import sys

import parser
import store
import mutations
import history as hist
import query
import ranking
import analytics


MUTATING = ("STEP", "INVEST", "PRICE")


def dispatch(tokens, state, records):
    command = parser.command_of(tokens)
    if command == "INIT":
        lines = mutations.do_init(tokens, state)
        if not lines[0].startswith("ERR"):
            hist.clear(records)
        return lines
    if command in MUTATING:
        saved = store.snapshot(state)
        if command == "STEP":
            lines = mutations.do_step(tokens, state)
        elif command == "INVEST":
            lines = mutations.do_invest(tokens, state)
        else:
            lines = mutations.do_price(tokens, state)
        if not lines[0].startswith("ERR"):
            hist.record(records, command, saved)
        return lines
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        return [hist.undo(records, state)]
    if command == "QUERY":
        return query.do_query(tokens, state, records)
    if command == "STATS":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        if not state["initialized"]:
            return ["ERR NO_INIT"]
        return analytics.stats_lines(state)
    if command == "EVAL":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        if not state["initialized"]:
            return ["ERR NO_INIT"]
        return analytics.eval_lines(state)
    if command == "RANK":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        if not state["initialized"]:
            return ["ERR NO_INIT"]
        return ranking.rank_lines(state)
    return ["ERR UNKNOWN"]


def main():
    state = store.new_state()
    records = hist.new_history()
    for raw in sys.stdin:
        tokens = parser.split_tokens(raw)
        if not tokens:
            continue
        command = parser.command_of(tokens)
        if command == "QUIT":
            break
        try:
            lines = dispatch(tokens, state, records)
        except Exception:
            lines = ["ERR SYNTAX"]
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
