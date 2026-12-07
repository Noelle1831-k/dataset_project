"""stdin -> stdout command router for the space exploration simulator."""

import sys

import analytics
import history
import mutations
import parser
import query
import store


def cmd_init(game, tokens):
    """INIT rebuilds the universe from scratch."""
    if len(tokens) != 3:
        return "ERR SYNTAX"
    credits = parser.parse_int(tokens[1], 0, 1000000)
    fuel = parser.parse_int(tokens[2], 0, 1000000)
    if credits is None or fuel is None:
        return "ERR ARG"
    store.reset(game, credits, fuel)
    return "OK INIT credits=%d fuel=%d" % (credits, fuel)


def dispatch(game, tokens):
    """Route one tokenized line; returns None to terminate the session."""
    verb = parser.upper(tokens[0])
    if verb == "QUIT":
        return None
    if verb == "INIT":
        return cmd_init(game, tokens)
    known = ("BUILD", "RESEARCH", "COLONY", "RAID", "UNDO", "QUERY", "STATS")
    if verb not in known:
        return "ERR SYNTAX"
    if not game.ready:
        return "ERR STATE"
    if verb == "BUILD":
        return mutations.cmd_build(game, tokens)
    if verb == "RESEARCH":
        return mutations.cmd_research(game, tokens)
    if verb == "COLONY":
        return mutations.cmd_colony(game, tokens)
    if verb == "RAID":
        return mutations.cmd_raid(game, tokens)
    if verb == "UNDO":
        if len(tokens) != 1:
            return "ERR SYNTAX"
        return history.cmd_undo(game)
    if verb == "QUERY":
        return query.cmd_query(game, tokens)
    if len(tokens) != 1:
        return "ERR SYNTAX"
    return analytics.stats_line(game)


def main():
    """Read lines until EOF or QUIT and print each command response."""
    game = store.Game()
    for raw in sys.stdin:
        tokens = parser.tokenize(raw)
        if not tokens:
            continue
        result = dispatch(game, tokens)
        if result is None:
            break
        if isinstance(result, list):
            for line in result:
                print(line)
        else:
            print(result)
    return 0


if __name__ == "__main__":
    sys.exit(main())
