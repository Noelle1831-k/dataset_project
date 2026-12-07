"""stdin-to-stdout command router for the pattern block puzzle."""

import sys
from parser import tokenize, parse_int, valid_id, valid_shape, command_error
from store import AppState
import mutations
import history
import query
import analytics


def handle_init(state, tokens):
    if len(tokens) != 3:
        return [command_error("ARGS")]
    width = parse_int(tokens[1])
    height = parse_int(tokens[2])
    if width is None or height is None:
        return [command_error("ARGS")]
    if width < 1 or width > 40 or height < 1 or height > 40:
        return [command_error("RANGE")]
    state.reset(width, height)
    return ["OK INIT %d %d" % (width, height)]


def handle_add(state, tokens):
    if len(tokens) != 4:
        return [command_error("ARGS")]
    if not valid_id(tokens[1]):
        return [command_error("ID")]
    if not valid_shape(tokens[2]):
        return [command_error("SHAPE")]
    size = parse_int(tokens[3])
    if size is None:
        return [command_error("ARGS")]
    return [mutations.handle_add(state, tokens[1], tokens[2], size)]


def handle_place(state, tokens):
    if len(tokens) != 5:
        return [command_error("ARGS")]
    x = parse_int(tokens[2])
    y = parse_int(tokens[3])
    rot = parse_int(tokens[4])
    if x is None or y is None or rot is None:
        return [command_error("ARGS")]
    return [mutations.handle_place(state, tokens[1], x, y, rot)]


def handle_remove(state, tokens):
    if len(tokens) != 2:
        return [command_error("ARGS")]
    return [mutations.handle_remove(state, tokens[1])]


def handle_undo(state, tokens):
    if len(tokens) > 2:
        return [command_error("ARGS")]
    count = 1
    if len(tokens) == 2:
        count = parse_int(tokens[1])
        if count is None:
            return [command_error("ARGS")]
    if count < 1:
        return [command_error("RANGE")]
    done = history.undo_many(state, count)
    return ["OK UNDO %d" % done]


def handle_query(state, tokens):
    if len(tokens) < 2:
        return [command_error("ARGS")]
    topic = tokens[1]
    if topic == "BOARD":
        if len(tokens) != 2:
            return [command_error("ARGS")]
        return query.query_board(state)
    if topic == "PIECE":
        if len(tokens) != 3:
            return [command_error("ARGS")]
        return query.query_piece(state, tokens[2])
    if topic == "FREE":
        if len(tokens) != 2:
            return [command_error("ARGS")]
        return query.query_free(state)
    if topic == "TOP":
        if len(tokens) != 3:
            return [command_error("ARGS")]
        limit = parse_int(tokens[2])
        if limit is None:
            return [command_error("ARGS")]
        if limit < 1:
            return [command_error("RANGE")]
        return query.query_top(state, limit)
    if topic == "HINT":
        if len(tokens) != 2:
            return [command_error("ARGS")]
        return query.query_hint(state)
    return [command_error("CMD")]


def execute(state, line):
    tokens = tokenize(line)
    if not tokens:
        return []
    command = tokens[0]
    if command == "QUIT":
        if len(tokens) != 1:
            return [command_error("ARGS")]
        return None
    if command == "INIT":
        return handle_init(state, tokens)
    if not state.initialized:
        return [command_error("STATE")]
    if command == "ADD":
        return handle_add(state, tokens)
    if command == "PLACE":
        return handle_place(state, tokens)
    if command == "REMOVE":
        return handle_remove(state, tokens)
    if command == "UNDO":
        return handle_undo(state, tokens)
    if command == "QUERY":
        return handle_query(state, tokens)
    if command == "STATS":
        if len(tokens) != 1:
            return [command_error("ARGS")]
        return [analytics.stats_line(state)]
    return [command_error("CMD")]


def main():
    state = AppState()
    for line in sys.stdin:
        result = execute(state, line)
        if result is None:
            break
        for output in result:
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
