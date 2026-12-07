"""Command router and stdin -> stdout execution loop. EOF/QUIT exit 0."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(game, toks):
    name = toks[0].upper()
    if name == "INIT":
        return mutations.cmd_init(game, toks)
    if name == "SPAWN":
        return mutations.cmd_spawn(game, toks)
    if name == "SHOT":
        return mutations.cmd_shot(game, toks)
    if name == "UNDO":
        return history.cmd_undo(game, toks)
    if name == "QUERY":
        return query.cmd_query(game, toks)
    if name == "RANK":
        return ranking.cmd_rank(game, toks)
    if name == "STATUS":
        return query.cmd_status(game, toks)
    if name == "STATS":
        return analytics.cmd_stats(game, toks)
    return ["ERR UNKNOWN_CMD"]


def run(stream):
    game = store.Game()
    for raw in stream:
        toks = parser.tokens(raw)
        if len(toks) == 0:
            continue
        if toks[0].upper() == "QUIT":
            if len(toks) != 1:
                print("ERR BAD_ARGS")
                continue
            print("BYE")
            return 0
        for line in dispatch(game, toks):
            print(line)
    return 0


def main():
    code = run(sys.stdin)
    return code


if __name__ == "__main__":
    sys.exit(main())
