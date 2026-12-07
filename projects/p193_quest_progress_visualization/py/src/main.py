import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def numeric_error(tokens, count):
    if len(tokens) != count + 1:
        return "ERR ARGS"
    for token in tokens[1:]:
        if parser.parse_int(token) is None:
            return "ERR NUM"
    return None


def dispatch(state, tokens):
    command = tokens[0].upper()
    if command == "QUIT":
        if len(tokens) != 1:
            return ["ERR ARGS"], True
        return ["OK QUIT"], False
    if command == "INIT":
        if len(tokens) != 1:
            return ["ERR ARGS"], True
        state["quests"] = []
        history.clear(state)
        return ["OK INIT"], True
    if command == "ADD":
        error = numeric_error(tokens, 4)
        if error is not None:
            return [error], True
        values = parser.parse_numeric_args(tokens, 4)
        return [mutations.add_quest(state, *values)], True
    if command == "UPDATE":
        error = numeric_error(tokens, 4)
        if error is not None:
            return [error], True
        values = parser.parse_numeric_args(tokens, 4)
        return [mutations.update_quest(state, *values)], True
    if command == "ACT":
        error = numeric_error(tokens, 2)
        if error is not None:
            return [error], True
        values = parser.parse_numeric_args(tokens, 2)
        return [mutations.apply_act(state, *values)], True
    if command == "REMOVE":
        error = numeric_error(tokens, 1)
        if error is not None:
            return [error], True
        values = parser.parse_numeric_args(tokens, 1)
        return [mutations.remove_quest(state, *values)], True
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARGS"], True
        if not history.undo(state):
            return ["ERR NO_HISTORY"], True
        return ["OK UNDO"], True
    if command == "VIEW":
        view = parser.parse_view(tokens)
        if view is None:
            return ["ERR ARGS"], True
        mode, value = view
        if mode == "id":
            return [query.render_one(state, value)], True
        if mode == "rank":
            return ranking.render_rank(state, value), True
        if mode == "stats":
            return [analytics.format_stats(state)], True
        return query.render_list(state, mode), True
    return ["ERR UNKNOWN_CMD"], True


def main():
    state = store.new_state()
    state["history"] = []
    while True:
        line = sys.stdin.readline()
        if line == "":
            break
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        lines, running = dispatch(state, tokens)
        for output in lines:
            print(output)
        if not running:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
