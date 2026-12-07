import sys

import analytics
import history
import mutations
import query
import ranking
from parser import arg_numbers, error, ok, tokenize
from store import init_game

COMMANDS = ["INIT", "RECRUIT", "DEVELOP", "ATTACK", "MOVE", "UNDO", "STEP",
            "STATE", "QUERY", "RANK", "STATS", "SCORE", "QUIT"]


def do_init(tokens):
    values, code = arg_numbers(tokens, 2)
    if values is None:
        return None, error(code)
    count, gold = values
    if count < 1 or count > 64:
        return None, error("BAD_TERRITORY")
    if gold < 0 or gold > 1000000:
        return None, error("BAD_GOLD")
    game = init_game(count, gold)
    history.clear(game)
    return game, ok("INIT", count, gold)


def dispatch(game, tokens):
    name = tokens[0]
    if name not in COMMANDS:
        return "ERR BAD_COMMAND"
    if name == "INIT":
        fresh, line = do_init(tokens)
        return line
    if name == "STEP":
        if len(tokens) != 1:
            return error("BAD_ARGC")
        return mutations.step(game)
    if name == "UNDO":
        if len(tokens) != 1:
            return error("BAD_ARGC")
        undone = history.undo(game)
        if undone is None:
            return error("NOTHING_TO_UNDO")
        return ok("UNDO", undone)
    if name == "STATS":
        if len(tokens) != 1:
            return error("BAD_ARGC")
        return analytics.stats_text(game)
    if name == "SCORE":
        if len(tokens) != 1:
            return error("BAD_ARGC")
        return analytics.report_line(game)
    values, code = arg_numbers(tokens, 2 if name in ("RECRUIT",) else (3 if name in ("ATTACK", "MOVE") else 1))
    if values is None:
        return error(code)
    if name == "RECRUIT":
        return mutations.recruit(game, values[0], values[1])
    if name == "DEVELOP":
        return mutations.develop(game, values[0])
    if name == "MOVE":
        return mutations.move(game, values[0], values[1], values[2])
    if name == "ATTACK":
        return mutations.attack(game, values[0], values[1], values[2])
    if name == "STATE":
        return query.state_text(game, values[0])
    if name == "QUERY":
        return "\n".join(query.owner_lines(game, values[0]))
    return "\n".join(ranking.rank_lines(game, values[0]))


def main():
    game = None
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        name = tokens[0]
        if name == "QUIT":
            break
        if game is None and name != "INIT":
            print(error("NO_INIT"))
            continue
        if name == "INIT":
            fresh, line = do_init(tokens)
            if fresh is not None:
                game = fresh
            print(line)
            continue
        print(dispatch(game, tokens))
    return 0


if __name__ == "__main__":
    sys.exit(main())
