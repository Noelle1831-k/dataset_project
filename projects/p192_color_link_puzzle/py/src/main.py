import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(game, tokens):
    command = tokens[0].upper()
    if command == "INIT":
        return [mutations.init_game(game, tokens)]
    if command == "ADD":
        return [mutations.add_block(game, tokens)]
    if command == "LINK":
        return [mutations.link_blocks(game, tokens)]
    if command == "UNDO":
        return [history.undo(game, tokens)]
    if command == "QUERY":
        return [query.handle_query(game, tokens)]
    if command == "RANK":
        return ranking.rank_links(game, tokens)
    if command == "STATS":
        return analytics.handle_stats(game, tokens)
    return [parser.fail("UNKNOWN")]


def run():
    game = store.create_game()
    for raw in sys.stdin:
        tokens = parser.tokenize(raw)
        if tokens is None:
            continue
        if tokens[0].upper() == "QUIT":
            break
        for line in dispatch(game, tokens):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(run())
