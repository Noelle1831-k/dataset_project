"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser as lex
import query
import ranking
import store as arena

def dispatch(st, hist, toks):
    cmd = lex.upper_word(toks[0])
    if cmd == "INIT":
        return mutations.do_init(st, hist, toks)
    if cmd == "ADD":
        return mutations.do_add(st, hist, toks)
    if cmd == "ACT":
        return mutations.do_act(st, hist, toks)
    if cmd == "TICK":
        return mutations.do_tick(st, hist, toks)
    if cmd == "UNDO":
        return history.do_undo(st, hist, toks)
    if cmd == "QUERY":
        return query.do_query(st, toks)
    if cmd == "RANK":
        return ranking.do_rank(st, toks)
    if cmd == "STATS":
        return analytics.do_stats(st, toks)
    if cmd == "STATE":
        return query.do_state(st, toks)
    return [lex.err("UNKNOWN_CMD")]


def run():
    st = arena.Store()
    hist = history.History(arena.UNDO_LIMIT)
    for raw in sys.stdin:
        toks = lex.tokenize(raw)
        if len(toks) == 0:
            continue
        if lex.upper_word(toks[0]) == "QUIT":
            break
        for line in dispatch(st, hist, toks):
            print(line)


if __name__ == "__main__":
    run()
