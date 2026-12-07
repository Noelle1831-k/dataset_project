"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def handle(state, hist, tokens):
    command, args = parser.parse_command(tokens)
    if command == "INIT":
        if len(args) != 1:
            return ["ERR E_ARGS"]
        budget = parser.parse_int(args[0])
        if budget is None or budget < 0 or budget > mutations.MAX_BUDGET:
            return ["ERR E_ARGS"]
        state.reset(budget)
        hist.clear()
        return ["OK init budget=" + str(budget)]
    if command == "BOOK":
        if len(args) != 5:
            return ["ERR E_ARGS"]
        if not parser.valid_id(args[0]) or not parser.valid_genre(args[1]):
            return ["ERR E_ARGS"]
        fee = parser.parse_int(args[2])
        draw = parser.parse_int(args[3])
        slot = parser.parse_int(args[4])
        return [mutations.book(state, hist, args[0], args[1], fee, draw, slot)]
    if command == "CANCEL":
        if len(args) != 1 or not parser.valid_id(args[0]):
            return ["ERR E_ARGS"]
        return [mutations.cancel(state, hist, args[0])]
    if command == "PRICE":
        if len(args) != 1:
            return ["ERR E_ARGS"]
        return [mutations.set_price(state, hist, parser.parse_int(args[0]))]
    if command == "STEP":
        if len(args) != 1:
            return ["ERR E_ARGS"]
        days = parser.parse_int(args[0])
        return mutations.step(state, hist, days, analytics.format_day)
    if command == "UNDO":
        if len(args) != 0:
            return ["ERR E_ARGS"]
        return [hist.undo(state)]
    if command == "LIST":
        if len(args) == 0:
            return query.list_lines(state, None)
        if len(args) == 1 and parser.valid_genre(args[0]):
            return query.list_lines(state, args[0])
        return ["ERR E_ARGS"]
    if command == "TOP":
        if len(args) != 1:
            return ["ERR E_ARGS"]
        limit = parser.parse_int(args[0])
        if limit is None or limit < 1 or limit > store.SLOT_COUNT:
            return ["ERR E_ARGS"]
        return ranking.top_lines(state, limit)
    if command == "STATS":
        if len(args) != 0:
            return ["ERR E_ARGS"]
        return analytics.stats_lines(state)
    if command == "STATE":
        if len(args) != 0:
            return ["ERR E_ARGS"]
        return [query.state_line(state)]
    return ["ERR E_CMD"]


def run_session(stream):
    state = store.Festival()
    hist = history.History()
    while True:
        line = stream.readline()
        if line == "":
            break
        tokens = parser.tokenize(line)
        if len(tokens) == 0:
            continue
        if tokens[0].upper() == "QUIT":
            if len(tokens) == 1:
                break
            print("ERR E_ARGS")
            continue
        for output in handle(state, hist, tokens):
            print(output)
    return 0


def main(argv):
    return run_session(sys.stdin)


if __name__ == "__main__":
    sys.exit(main(sys.argv))
