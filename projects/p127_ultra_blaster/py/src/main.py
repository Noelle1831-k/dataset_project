"""Ultra Blaster command router and stdin-to-stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def op_init(ctx, args):
    if len(args) != 3:
        return parser.fail("ARGS")
    width = parser.parse_sector(args[0])
    height = parser.parse_sector(args[1])
    fuel = parser.bounded_uint(args[2], 0, store.FUEL_CAP)
    if width is None or height is None or fuel is None:
        return parser.fail("DOMAIN")
    ctx["state"] = store.init_state(width, height, fuel)
    history.clear(ctx["hist"])
    return "OK INIT {} {}".format(width, height)


def dispatch(ctx, tokens):
    cmd = tokens[0].upper()
    args = tokens[1:]
    state = ctx["state"]
    if cmd == "INIT":
        return op_init(ctx, args), False
    if cmd == "QUIT":
        return "", True
    if state is None:
        return parser.fail("NO_INIT"), False
    if cmd == "SPAWN":
        return mutations.op_spawn(state, ctx["hist"], args), False
    if cmd == "MOVE":
        return mutations.op_move(state, ctx["hist"], args), False
    if cmd == "FIRE":
        return mutations.op_fire(state, ctx["hist"], args), False
    if cmd == "UPGRADE":
        return mutations.op_upgrade(state, ctx["hist"], args), False
    if cmd == "UNDO":
        return history.undo(ctx["hist"], state), False
    if cmd == "QUERY":
        return query.op_query(state, args), False
    if cmd == "RANK":
        return ranking.op_rank(state, args), False
    if cmd == "STATS":
        return analytics.op_stats(state), False
    if cmd == "STATE":
        return analytics.op_state(state), False
    return parser.fail("UNKNOWN"), False


def run():
    ctx = {"state": None, "hist": []}
    for raw in sys.stdin:
        tokens = parser.tokenize(raw)
        if len(tokens) == 0:
            continue
        reply, stop = dispatch(ctx, tokens)
        if stop:
            break
        if reply != "":
            print(reply)
    return 0


def main():
    sys.exit(run())


if __name__ == "__main__":
    main()
