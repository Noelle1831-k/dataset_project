"""Traffic Watcher command router and stdin/stdout loop."""

import sys

import analytics
import mutations
import ranking
from history import History
from parser import int_field, split_tokens, valid_status
from query import select_segments
from store import Store


def dispatch(tokens, store, history):
    command = tokens[0]
    if command == "ADD":
        return mutations.mutate_add(store, history, tokens)
    if command == "UPD":
        return mutations.mutate_upd(store, history, tokens)
    if command == "DEL":
        return mutations.mutate_del(store, history, tokens)
    if command == "OBS":
        return mutations.mutate_obs(store, history, tokens)
    if command == "TOP":
        if len(tokens) not in (2, 3):
            return ["ERR SYNTAX"]
        limit, err = int_field(tokens[1], 1, 1000)
        if err:
            return [err]
        wanted = tokens[2] if len(tokens) == 3 else "ANY"
        if wanted != "ANY" and not valid_status(wanted):
            return ["ERR SYNTAX"]
        chosen = ranking.top_segments(store, limit, wanted)
        if not chosen:
            return ["NONE"]
        return ranking.build_rank_lines(chosen)
    if command == "STATS":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        return [analytics.format_stats(analytics.compute_stats(store.all_segments()))]
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        if history.is_empty():
            return ["ERR EMPTY"]
        action = history.undo(store)
        return ["UNDO %s" % action]
    if command == "QUIT":
        return []
    return ["ERR UNKNOWN"]


def run(stream):
    store = Store()
    history = History()
    for raw_line in stream:
        tokens = split_tokens(raw_line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for line in dispatch(tokens, store, history):
            print(line)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
