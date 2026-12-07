"""Read-only board queries, scanning and state rendering."""


def active_cells(board):
    cells = []
    for r in range(board.rows):
        for c in range(board.cols):
            if board.cells[r][c] == 1:
                cells.append((r, c))
    return cells


def count_report(board):
    on = len(active_cells(board))
    total = board.rows * board.cols
    return "COUNT on=%d off=%d total=%d" % (on, total - on, total)


def row_string(board, r):
    digits = []
    for c in range(board.cols):
        digits.append(str(board.cells[r][c]))
    return "".join(digits)


def render_state(board):
    lines = ["STATE %d %d" % (board.rows, board.cols)]
    for r in range(board.rows):
        lines.append(row_string(board, r))
    return lines
