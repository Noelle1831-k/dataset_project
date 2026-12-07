"""stdin -> stdout command router for the TimeMaster simulator."""

import sys

import parser
import store
import mutations
import history
import query
import ranking
import analytics


def handle_init(state, args):
    """INIT resets the engine and must be the first accepted command."""
    if len(args) != 1:
        return (state, ["ERR ARGS"], False)
    cap, ok = parser.parse_int(args[0], 1, 1440)
    if not ok:
        return (state, ["ERR INIT_CAP"], False)
    return (store.new_state(cap), ["OK INIT %d" % cap], True)


def handle_report(state, stack, toks):
    """REPORT <LIST|RANK|STATS|TAGS|STATE> [arg]."""
    if len(toks) < 2:
        return ["ERR ARGS"]
    mode = toks[1]
    if mode == "LIST":
        if len(toks) != 3:
            return ["ERR ARGS"]
        tag_filter, ok = parser.parse_tag_filter(toks[2])
        if not ok:
            return ["ERR TAG"]
        return query.list_report(state, tag_filter)
    if mode == "RANK":
        if len(toks) != 3:
            return ["ERR ARGS"]
        k, ok = parser.parse_int(toks[2], 1, 1000)
        if not ok:
            return ["ERR K"]
        return ranking.rank_report(state, k)
    if mode == "STATS":
        if len(toks) != 2:
            return ["ERR ARGS"]
        return [analytics.stats_report(state)]
    if mode == "TAGS":
        if len(toks) != 2:
            return ["ERR ARGS"]
        return analytics.tags_report(state)
    if mode == "STATE":
        if len(toks) != 2:
            return ["ERR ARGS"]
        return [query.summarize_state(state, history.depth(stack))]
    return ["ERR MODE"]


def dispatch(state, stack, toks):
    """Route one tokenized line; returns (new_state, output_lines, stop)."""
    cmd = toks[0]
    args = toks[1:]
    if cmd == "QUIT":
        return (state, ["BYE"], True)
    if cmd == "INIT":
        state, lines, fresh = handle_init(state, args)
        if fresh:
            history.clear(stack)
        return (state, lines, False)
    if state is None:
        return (state, ["ERR NO_INIT"], False)
    if cmd == "ADD":
        return (state, mutations.add_task(state, stack, args), False)
    if cmd == "UPDATE":
        return (state, mutations.update_task(state, stack, args), False)
    if cmd == "DEL":
        return (state, mutations.delete_task(state, stack, args), False)
    if cmd == "STEP":
        return (state, mutations.step_days(state, stack, args), False)
    if cmd == "UNDO":
        if len(args) != 0:
            return (state, ["ERR ARGS"], False)
        return (state, history.undo(state, stack), False)
    if cmd == "REPORT":
        return (state, handle_report(state, stack, toks), False)
    return (state, ["ERR SYNTAX"], False)


def main():
    state = None
    stack = []
    for raw in sys.stdin:
        if parser.is_blank(raw):
            continue
        toks = parser.tokenize(raw)
        state, lines, stop = dispatch(state, stack, toks)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
