"""CLI dispatcher for the Block Slide Escape engine."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def failed(state, code):
    state["stats"]["failed"] += 1
    return ["ERR " + code]


def run_init(state, level):
    store.reset_state(state, level)
    return ["INIT level=%d rows=%d cols=%d player=0,0 exit=%d,%d blocks=%d" % (
        level, state["rows"], state["cols"], state["exit"][0], state["exit"][1],
        len(state["blocks"]))]


def run_block(state, args):
    action = args[0]
    if action == "ADD":
        bid, r, c, w, h = args[1:]
        error = mutations.add_block(state, bid, r, c, w, h)
        if error is not None:
            return failed(state, error[4:])
        return ["BLOCK ADD id=%s r=%d c=%d w=%d h=%d" % (bid, r, c, w, h)]
    if action == "DEL":
        bid = args[1]
        error = mutations.delete_block(state, bid)
        if error is not None:
            return failed(state, error[4:])
        return ["BLOCK DEL id=%s" % bid]
    bid, direction, dr, dc, steps = args[1:]
    error = mutations.slide_block(state, bid, dr, dc, steps)
    if error is not None:
        return failed(state, error[4:])
    block = state["blocks"][bid]
    return ["BLOCK MOVE id=%s dir=%s steps=%d r=%d c=%d" % (
        bid, direction, steps, block["r"], block["c"])]


def run_move(state, args):
    direction, dr, dc = args
    error = mutations.move_player(state, dr, dc)
    if error is not None:
        return failed(state, error[4:])
    player = state["player"]
    return ["MOVE dir=%s player=%d,%d moves=%d status=%s" % (
        direction, player[0], player[1], state["moves"], state["status"])]


def run_undo(state, args):
    count = args[0]
    if not history.undo(state, count):
        return failed(state, "UNDO_LIMIT")
    player = state["player"]
    return ["UNDO n=%d status=%s player=%d,%d history=%d" % (
        count, state["status"], player[0], player[1], len(state["history"]))]


def run_state(state, args):
    kind = args[0]
    if kind == "ALL":
        return [query.summary(state)]
    if kind == "BLOCK":
        line = query.block_info(state, args[1])
        if line is None:
            return failed(state, "NO_BLOCK")
        return [line]
    line = query.cell_info(state, args[1], args[2])
    return [line]


def dispatch(state, command, args):
    if command == "INIT":
        return run_init(state, args[0])
    if command == "BLOCK":
        return run_block(state, args)
    if command == "MOVE":
        return run_move(state, args)
    if command == "UNDO":
        return run_undo(state, args)
    if command == "STATE":
        if state["status"] == "IDLE":
            return failed(state, "STATE")
        return run_state(state, args)
    if command == "STATS":
        return [analytics.stats_line(state)]
    if command == "RANK":
        return ranking.rank_records(state, args[0])
    return failed(state, "CMD")


def main():
    state = store.make_state()
    for line in sys.stdin:
        parts = parser.split_line(line)
        if not parts:
            continue
        routed = parser.route(parts)
        if routed is None:
            state["stats"]["failed"] += 1
            print("ERR ARG")
            continue
        command, args = routed
        if command == "QUIT":
            break
        for output in dispatch(state, command, args):
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
