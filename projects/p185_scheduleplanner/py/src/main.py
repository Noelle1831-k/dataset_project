"""stdin -> stdout command router for the schedule planner."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store

RANK_MIN = 1
RANK_MAX = 1000


def emit_error(code):
    print("ERR " + code)


def run_rank(state, args):
    if len(args) != 1:
        return "BAD_ARGS"
    limit = parser.parse_int(args[0])
    if not parser.in_range(limit, RANK_MIN, RANK_MAX):
        return "BAD_ARGS"
    for row in ranking.top_k(state, limit):
        print(row)
    return None


def handle(state, line):
    tokens = parser.tokenize(line)
    if not tokens:
        return True
    word = tokens[0]
    args = tokens[1:]
    if word == "QUIT":
        if args:
            emit_error("BAD_ARGS")
            return True
        return False
    if word == "ADD":
        code = mutations.do_add(state, args)
    elif word == "UPD":
        code = mutations.do_upd(state, args)
    elif word == "DEL":
        code = mutations.do_del(state, args)
    elif word == "PLAN":
        code = mutations.do_plan(state, args)
    elif word == "DONE":
        code = mutations.do_done(state, args)
    elif word == "UNDO":
        code = "BAD_ARGS" if args else history.undo(state)
    elif word == "LIST":
        code = "BAD_ARGS" if args else None
        if code is None:
            for row in query.list_tasks(state):
                print(row)
    elif word == "RANK":
        code = run_rank(state, args)
    elif word == "STATS":
        code = "BAD_ARGS" if args else None
        if code is None:
            print(analytics.stats_line(state))
    else:
        emit_error("UNKNOWN")
        return True
    if code is not None:
        emit_error(code)
    return True


def run(stream):
    state = store.new_store()
    active = True
    while active:
        raw = stream.readline()
        if not raw:
            break
        active = handle(state, raw)
        if active and len(state["hist"]) > history.MAX_HISTORY:
            history.clear(state)
    return 0


def main():
    code = run(sys.stdin)
    return code


if __name__ == "__main__":
    sys.exit(main())
