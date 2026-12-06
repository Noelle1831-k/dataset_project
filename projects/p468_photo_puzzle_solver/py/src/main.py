"""Command-line router for the photo puzzle solver line protocol."""

import sys

try:
    from . import analytics
    from . import mutations
    from . import parser
    from . import query
    from . import store
except ImportError:
    import analytics
    import mutations
    import parser
    import query
    import store


def emit(text):
    print(text)


def handle_add(store_obj, tokens):
    if len(tokens) != 6:
        return "ERR ARGS"
    puzzle_id, category = tokens[1], tokens[2]
    if not parser.valid_id(puzzle_id) or not parser.valid_category(category):
        return "ERR ARG"
    rows = parser.to_int(tokens[3])
    cols = parser.to_int(tokens[4])
    seed = parser.to_int(tokens[5])
    if not parser.in_range(rows, 1, store.MAX_SIDE):
        return "ERR ARG"
    if not parser.in_range(cols, 1, store.MAX_SIDE):
        return "ERR ARG"
    if rows * cols > store.MAX_CELLS:
        return "ERR DOMAIN"
    if not parser.in_range(seed, 0, 1000000):
        return "ERR ARG"
    if store_obj.exists(puzzle_id):
        return "ERR EXISTS"
    puzzle = store.Puzzle(puzzle_id, category, rows, cols, seed)
    store_obj.add(puzzle)
    return "ADD %s %d %d" % (
        puzzle_id,
        puzzle.n,
        analytics.completion_pct(puzzle),
    )


def handle_swap(store_obj, tokens):
    if len(tokens) != 4:
        return "ERR ARGS"
    puzzle = store_obj.get(tokens[1])
    if puzzle is None:
        return "ERR NOT_FOUND"
    first = parser.to_int(tokens[2])
    second = parser.to_int(tokens[3])
    if not parser.in_range(first, 0, puzzle.n - 1):
        return "ERR RANGE"
    if not parser.in_range(second, 0, puzzle.n - 1):
        return "ERR RANGE"
    if first == second:
        return "ERR SAME"
    mutations.swap_slots(puzzle, first, second)
    return "SWAP %s %d" % (puzzle.puzzle_id, analytics.completion_pct(puzzle))


def handle_rotate(store_obj, tokens):
    if len(tokens) != 4:
        return "ERR ARGS"
    puzzle = store_obj.get(tokens[1])
    if puzzle is None:
        return "ERR NOT_FOUND"
    slot = parser.to_int(tokens[2])
    degrees = parser.to_int(tokens[3])
    if not parser.in_range(slot, 0, puzzle.n - 1):
        return "ERR RANGE"
    if degrees not in (90, 180, 270):
        return "ERR ARG"
    mutations.rotate_piece(puzzle, slot, degrees)
    return "ROTATE %s %d" % (puzzle.puzzle_id, analytics.completion_pct(puzzle))


def handle_hint(store_obj, tokens):
    if len(tokens) != 2:
        return "ERR ARGS"
    puzzle = store_obj.get(tokens[1])
    if puzzle is None:
        return "ERR NOT_FOUND"
    kind, first, second, gain = mutations.find_hint(puzzle)
    if kind == "rotate":
        return "HINT ROTATE %d %d" % (first, gain)
    if kind == "swap":
        return "HINT SWAP %d %d %d" % (first, second, gain)
    return "HINT NONE"


def handle_solve(store_obj, tokens):
    if len(tokens) != 2:
        return "ERR ARGS"
    puzzle = store_obj.get(tokens[1])
    if puzzle is None:
        return "ERR NOT_FOUND"
    moves = mutations.solve_puzzle(puzzle)
    return "SOLVE %s %d %d" % (
        puzzle.puzzle_id,
        moves,
        analytics.completion_pct(puzzle),
    )


def handle_undo(store_obj, tokens):
    if len(tokens) != 3:
        return "ERR ARGS"
    puzzle = store_obj.get(tokens[1])
    if puzzle is None:
        return "ERR NOT_FOUND"
    steps = parser.to_int(tokens[2])
    if not parser.in_range(steps, 0, 100000):
        return "ERR ARG"
    if steps > len(puzzle.history):
        return "ERR RANGE"
    mutations.history.undo(puzzle, steps)
    return "UNDO %s %d %d" % (
        puzzle.puzzle_id,
        steps,
        analytics.completion_pct(puzzle),
    )


def handle_list(store_obj, tokens):
    if len(tokens) not in (2, 3):
        return "ERR ARGS"
    category = tokens[1]
    if category != "*" and not parser.valid_category(category):
        return "ERR ARG"
    limit = None
    if len(tokens) == 3:
        limit = parser.to_int(tokens[2])
        if not parser.in_range(limit, 0, 100):
            return "ERR ARG"
    lines = query.list_lines(store_obj, category, limit)
    return "\n".join(lines)


def handle_stats(store_obj, tokens):
    if len(tokens) != 1:
        return "ERR ARGS"
    return analytics.stats_line(store_obj)


def dispatch(store_obj, line):
    tokens = parser.tokenize(line)
    if not tokens:
        return None
    command = tokens[0]
    if command == "ADD":
        return handle_add(store_obj, tokens)
    if command == "SWAP":
        return handle_swap(store_obj, tokens)
    if command == "ROTATE":
        return handle_rotate(store_obj, tokens)
    if command == "HINT":
        return handle_hint(store_obj, tokens)
    if command == "SOLVE":
        return handle_solve(store_obj, tokens)
    if command == "UNDO":
        return handle_undo(store_obj, tokens)
    if command == "LIST":
        return handle_list(store_obj, tokens)
    if command == "STATS":
        return handle_stats(store_obj, tokens)
    return "ERR UNKNOWN_CMD"


def main():
    store_obj = store.Store()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        tokens = parser.tokenize(line)
        if tokens and tokens[0] == "QUIT":
            break
        result = dispatch(store_obj, line)
        if result is not None:
            emit(result)
    return 0


if __name__ == "__main__":
    sys.exit(main())
