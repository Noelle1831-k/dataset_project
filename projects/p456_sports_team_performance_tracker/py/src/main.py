"""Command router and stdin-to-stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store as store_mod


def dispatch(verb, args, st, hist):
    if verb == "TEAM":
        return [mutations.apply_team(st, hist, args)]
    if verb == "GAME":
        return [mutations.apply_game(st, hist, args)]
    if verb == "UPDATE":
        return [mutations.apply_update(st, hist, args)]
    if verb == "DEL":
        return [mutations.apply_del(st, hist, args)]
    if verb == "UNDO":
        if len(args) != 0:
            return ["ERR USAGE"]
        return [hist.undo(st)]
    if verb == "LIST":
        return query.list_games(st, args)
    if verb == "STATS":
        return analytics.cmd_stats(st, args)
    if verb == "RANK":
        return ranking.cmd_rank(st, args)
    return ["ERR SYNTAX"]


def run(lines):
    st = store_mod.Store()
    hist = history.History()
    outputs = []
    for raw in lines:
        verb, args = parser.parse_command(raw)
        if verb is None:
            continue
        if verb == "QUIT":
            break
        for line in dispatch(verb, args, st, hist):
            if line:
                outputs.append(line)
    return outputs


def main():
    outputs = run(sys.stdin)
    for line in outputs:
        print(line)


if __name__ == "__main__":
    main()
