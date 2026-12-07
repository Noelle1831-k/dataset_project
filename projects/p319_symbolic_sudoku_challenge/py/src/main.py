"""stdin/stdout command router for the Symbolic Sudoku Challenge."""

import sys
import parser
import store
import mutations
import history
import query
import ranking
import analytics


def fail(code):
    """Emit the uniform recoverable error protocol."""
    print("ERR " + code)


def handle_init(board, tokens):
    """Validate and install one 81-character puzzle."""
    if len(tokens) != 2:
        fail(mutations.BAD_ARGS)
        return
    code = store.load_puzzle(board, tokens[1])
    if code != mutations.OK:
        fail(code)
        return
    history.clear_history(board)
    empties = store.CELLS - store.filled_count(board)
    print("INIT ok givens=%d empties=%d" % (board.givens_count, empties))


def handle_set(board, tokens):
    """Route SET through validation and append a reversible move."""
    if not board.ready:
        fail(mutations.NO_INIT)
        return
    if len(tokens) != 4:
        mutations.note_invalid(board)
        fail(mutations.BAD_ARGS)
        return
    row = parser.parse_coord(tokens[1])
    col = parser.parse_coord(tokens[2])
    symbol = parser.parse_symbol(tokens[3])
    if row is None or col is None or symbol is None:
        mutations.note_invalid(board)
        fail(mutations.BAD_ARGS)
        return
    code, previous = mutations.set_cell(board, row, col, symbol)
    if code != mutations.OK:
        fail(code)
        return
    history.record(board, row, col, previous, symbol, "set")
    print("SET %d %d %d" % (row, col, symbol))


def handle_clear(board, tokens):
    """Route CLEAR through validation and append a reversible move."""
    if not board.ready:
        fail(mutations.NO_INIT)
        return
    if len(tokens) != 3:
        mutations.note_invalid(board)
        fail(mutations.BAD_ARGS)
        return
    row = parser.parse_coord(tokens[1])
    col = parser.parse_coord(tokens[2])
    if row is None or col is None:
        mutations.note_invalid(board)
        fail(mutations.BAD_ARGS)
        return
    code, removed = mutations.clear_cell(board, row, col)
    if code != mutations.OK:
        fail(code)
        return
    history.record(board, row, col, removed, 0, "clear")
    print("CLEAR %d %d %d" % (row, col, removed))


def handle_undo(board, tokens):
    """Undo a default of one mutation, or the requested positive count."""
    if not board.ready:
        fail(mutations.NO_INIT)
        return
    if len(tokens) > 2:
        mutations.note_invalid(board)
        fail(mutations.BAD_ARGS)
        return
    count = 1
    if len(tokens) == 2:
        count = parser.parse_bounded(tokens[1], 1, 10000)
        if count is None:
            mutations.note_invalid(board)
            fail(mutations.BAD_ARGS)
            return
    undone = history.undo(board, count)
    print("UNDO %d" % undone)


def handle_hint(board, tokens):
    """Solve, select the MRV cell and apply exactly one undoable hint."""
    if not board.ready:
        fail(mutations.NO_INIT)
        return
    if len(tokens) != 1:
        mutations.note_invalid(board)
        fail(mutations.BAD_ARGS)
        return
    if query.is_complete(board):
        fail(mutations.COMPLETE)
        return
    hint = ranking.best_hint(board)
    if hint is None:
        mutations.note_invalid(board)
        fail(mutations.NO_SOLUTION)
        return
    row, col, symbol = hint
    code, previous = mutations.place_hint(board, row, col, symbol)
    if code != mutations.OK:
        fail(code)
        return
    history.record(board, row, col, previous, symbol, "hint")
    print("HINT %d %d %d" % (row, col, symbol))


def handle_check(board, tokens):
    """Report board validity, completeness and remaining blank cells."""
    if not board.ready:
        fail(mutations.NO_INIT)
        return
    if len(tokens) != 1:
        mutations.note_invalid(board)
        fail(mutations.BAD_ARGS)
        return
    print(query.check_status(board))


def handle_stats(board, tokens):
    """Report deterministic aggregate metrics."""
    if not board.ready:
        fail(mutations.NO_INIT)
        return
    if len(tokens) != 1:
        mutations.note_invalid(board)
        fail(mutations.BAD_ARGS)
        return
    print(analytics.stats_line(board))


def handle(board, tokens):
    """Dispatch one tokenized command; return False only for QUIT."""
    command = parser.command_name(tokens)
    if command == "QUIT":
        return False
    if command == "INIT":
        handle_init(board, tokens)
    elif command == "SET":
        handle_set(board, tokens)
    elif command == "CLEAR":
        handle_clear(board, tokens)
    elif command == "UNDO":
        handle_undo(board, tokens)
    elif command == "HINT":
        handle_hint(board, tokens)
    elif command == "CHECK":
        handle_check(board, tokens)
    elif command == "STATS":
        handle_stats(board, tokens)
    else:
        fail("UNKNOWN")
        if board.ready:
            board.invalid += 1
    return True


def main():
    """Read physical lines until EOF or QUIT and keep the exit status at zero."""
    board = store.new_board()
    for line in sys.stdin:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        if not handle(board, tokens):
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
