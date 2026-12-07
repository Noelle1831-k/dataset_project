"""Command router and stdin -> stdout execution loop for the Photo Filterizer."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import history
import mutations
import parser
import query
import ranking
import store as storage

QUIT = "__quit__"


def handle_load(state, tokens):
    if not parser.arity(tokens, 5):
        return "ERR BAD_ARGS"
    if not parser.valid_id(tokens[1]):
        return "ERR BAD_ID"
    if state.has(tokens[1]):
        return "ERR DUP_IMAGE"
    width = parser.parse_range(tokens[2], 1, storage.MAX_DIM)
    height = parser.parse_range(tokens[3], 1, storage.MAX_DIM)
    seed = parser.parse_range(tokens[4], 0, 255)
    if width is None or height is None or seed is None:
        return "ERR BAD_RANGE"
    if state.full():
        return "ERR LIMIT"
    image = state.add(tokens[1], width, height, seed)
    if image is None:
        return "ERR LIMIT"
    return "OK LOADED %s %d %d %d" % (image.ident, image.width, image.height, image.count)


def handle_filter(state, tokens):
    if not parser.arity(tokens, 4):
        return "ERR BAD_ARGS"
    if not parser.valid_id(tokens[1]):
        return "ERR BAD_ID"
    name = parser.parse_filter(tokens[2])
    if name is None:
        return "ERR BAD_FILTER"
    intensity = parser.parse_range(tokens[3], mutations.INTENSITY_MIN, mutations.INTENSITY_MAX)
    if intensity is None:
        return "ERR BAD_RANGE"
    image = state.get(tokens[1])
    if image is None:
        return "ERR NO_IMAGE"
    return mutations.apply_filter(state, image, name, intensity)


def handle_undo(state, tokens):
    if not parser.arity(tokens, 2):
        return "ERR BAD_ARGS"
    if not parser.valid_id(tokens[1]):
        return "ERR BAD_ID"
    image = state.get(tokens[1])
    if image is None:
        return "ERR NO_IMAGE"
    depth = history.undo(state, image)
    if depth is None:
        return "ERR EMPTY_HISTORY"
    return "OK UNDO %s %d" % (image.ident, depth)


def handle_preview(state, tokens):
    if not parser.arity(tokens, 2):
        return "ERR BAD_ARGS"
    if not parser.valid_id(tokens[1]):
        return "ERR BAD_ID"
    image = state.get(tokens[1])
    if image is None:
        return "ERR NO_IMAGE"
    return analytics.preview_line(image)


def handle_hist(state, tokens):
    if not parser.arity(tokens, 3):
        return "ERR BAD_ARGS"
    if not parser.valid_id(tokens[1]):
        return "ERR BAD_ID"
    image = state.get(tokens[1])
    if image is None:
        return "ERR NO_IMAGE"
    bucket = parser.parse_range(tokens[2], 0, query.BUCKETS - 1)
    if bucket is None:
        return "ERR BAD_RANGE"
    count = query.histogram(image, bucket)
    return "OK HIST %s %d %d %d" % (image.ident, bucket, count, image.count)


def selector(tokens, index):
    if len(tokens) <= index:
        return ("all", None)
    name = tokens[index]
    if name == "-":
        return ("ok", "-")
    if parser.parse_filter(name) is None:
        return ("bad", None)
    return ("ok", name)


def handle_list(state, tokens):
    if len(tokens) < 1 or len(tokens) > 2:
        return "ERR BAD_ARGS"
    kind, name = selector(tokens, 1)
    if kind == "bad":
        return "ERR BAD_FILTER"
    ids = query.selected_ids(state, name)
    return ranking.list_line(ids)


def handle_rank(state, tokens):
    if len(tokens) < 2 or len(tokens) > 3:
        return "ERR BAD_ARGS"
    limit = parser.parse_range(tokens[1], 0, storage.MAX_IMAGES)
    if limit is None:
        return "ERR BAD_RANGE"
    kind, name = selector(tokens, 2)
    if kind == "bad":
        return "ERR BAD_FILTER"
    ids = query.selected_ids(state, name)
    return ranking.rank_line(state, ids, limit)


def dispatch(state, tokens):
    command = tokens[0]
    if command == "LOAD":
        return handle_load(state, tokens)
    if command == "FILTER":
        return handle_filter(state, tokens)
    if command == "UNDO":
        return handle_undo(state, tokens)
    if command == "PREVIEW":
        return handle_preview(state, tokens)
    if command == "HIST":
        return handle_hist(state, tokens)
    if command == "LIST":
        return handle_list(state, tokens)
    if command == "RANK":
        return handle_rank(state, tokens)
    if command == "QUIT":
        return QUIT
    return "ERR UNKNOWN_COMMAND"


def main():
    state = storage.Store()
    for line in sys.stdin:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        result = dispatch(state, tokens)
        if result == QUIT:
            break
        print(result)
    return 0


if __name__ == "__main__":
    sys.exit(main())
