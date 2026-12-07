"""Board storage, initialization and structural validation."""

SIZE = 9
CELLS = 81
MAX_HISTORY = 20000


class Board:
    """Mutable state for one 9x9 first-order logic Sudoku grid."""

    def __init__(self):
        self.cells = [0] * CELLS
        self.givens = [False] * CELLS
        self.ready = False
        self.givens_count = 0
        self.moves = 0
        self.invalid = 0
        self.hints = 0
        self.undos = 0
        self.history = []


def index_of(row, col):
    """Map a one-based row/column pair onto the flat cell array."""
    return (row - 1) * SIZE + (col - 1)


def new_board():
    """Construct an empty, not-yet-initialized board."""
    return Board()


def reset_board(board):
    """Clear every field while preserving the Board object identity."""
    board.cells = [0] * CELLS
    board.givens = [False] * CELLS
    board.ready = False
    board.givens_count = 0
    board.moves = 0
    board.invalid = 0
    board.hints = 0
    board.undos = 0
    board.history = []


def count_conflicts(cells):
    """Count duplicate filled pairs across all rows, columns and boxes."""
    total = 0
    for start in range(0, CELLS, SIZE):
        for left in range(SIZE):
            value = cells[start + left]
            if value == 0:
                continue
            for right in range(left + 1, SIZE):
                if cells[start + right] == value:
                    total += 1
    for col in range(SIZE):
        for top in range(SIZE):
            value = cells[top * SIZE + col]
            if value == 0:
                continue
            for bottom in range(top + 1, SIZE):
                if cells[bottom * SIZE + col] == value:
                    total += 1
    for box_row in range(0, SIZE, 3):
        for box_col in range(0, SIZE, 3):
            for a in range(9):
                row_a = box_row + a // 3
                col_a = box_col + a % 3
                value = cells[row_a * SIZE + col_a]
                if value == 0:
                    continue
                for b in range(a + 1, 9):
                    row_b = box_row + b // 3
                    col_b = box_col + b % 3
                    if cells[row_b * SIZE + col_b] == value:
                        total += 1
    return total


def load_puzzle(board, text):
    """Validate and install an 81-character puzzle; return an error code or OK."""
    if len(text) != CELLS:
        return "BAD_PUZZLE"
    parsed = []
    givens = []
    for ch in text:
        if ch == "." or ch == "0":
            parsed.append(0)
            givens.append(False)
        elif "1" <= ch <= "9":
            parsed.append(ord(ch) - 48)
            givens.append(True)
        else:
            return "BAD_PUZZLE"
    if count_conflicts(parsed) > 0:
        return "INIT_CONFLICT"
    reset_board(board)
    board.cells = parsed
    board.givens = givens
    board.givens_count = sum(givens)
    board.ready = True
    return "OK"


def filled_count(board):
    """Count non-empty cells in the current grid."""
    total = 0
    for value in board.cells:
        if value != 0:
            total += 1
    return total
