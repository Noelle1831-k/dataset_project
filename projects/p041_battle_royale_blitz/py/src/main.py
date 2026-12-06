"""CLI router: stdin -> stdout line protocol, blank lines ignored."""
import sys
try:
    from . import parser
    from . import store
    from . import mutations
    from . import history
    from . import ranking
    from . import analytics
except ImportError:
    import parser
    import store
    import mutations
    import history
    import ranking
    import analytics

MAX_SIDE = 64
MIN_SIDE = 2


def init_arena(args):
    if len(args) != 1:
        return None, "ERR BAD_ARGS"
    n = parser.parse_int(args[0])
    if n is None:
        return None, "ERR BAD_ARGS"
    if n < MIN_SIDE or n > MAX_SIDE:
        return None, "ERR RANGE"
    return store.new_arena(n), "OK INIT " + str(n)


def state_line(a):
    return ("STATE " + str(a["n"]) + " " + str(a["zw"]) + " " + str(a["zh"]) + " " +
            str(store.count_alive(a)) + " " + str(a["kills"]) + " " +
            str(history.depth(a)))


def route(a, name, args):
    if name == "INIT":
        fresh, line = init_arena(args)
        if fresh is None and line.startswith("ERR"):
            return a, [line]
        return fresh, [line]
    if name == "SPAWN":
        return a, [mutations.do_spawn(a, args)]
    if name == "LOOT":
        return a, [mutations.do_loot(a, args)]
    if name == "MOVE":
        return a, [mutations.do_move(a, args)]
    if name == "ZONE":
        return a, [mutations.do_zone(a, args)]
    if name == "ATTACK":
        return a, [mutations.do_attack(a, args)]
    if name == "SQUAD":
        return a, [mutations.do_squad(a, args)]
    if name == "UNDO":
        return a, [history.undo(a, args)]
    if name == "RANK":
        return a, ranking.do_rank(a, args)
    if name == "STATE":
        if a is None:
            return a, ["ERR NO_INIT"]
        if len(args) != 0:
            return a, ["ERR BAD_ARGS"]
        return a, [state_line(a)]
    if name == "STATS":
        if a is None:
            return a, ["ERR NO_INIT"]
        if len(args) != 0:
            return a, ["ERR BAD_ARGS"]
        return a, analytics.stats_report(a)
    return a, ["ERR UNKNOWN"]


def main():
    arena = None
    out = []
    for raw in sys.stdin:
        name, args = parser.parse_cmd(raw)
        if name is None:
            continue
        if name == "QUIT" or name == "EOF":
            break
        arena, lines = route(arena, name, args)
        for line in lines:
            out.append(line)
    if out:
        print("\n".join(out))
    return 0


if __name__ == "__main__":
    sys.exit(main())
