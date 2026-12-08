"""Immutable-ish board entity and match/gravity invariants."""

COLOR_COUNT = 6
MIN_SIZE = 3
MAX_SIZE = 10
EMPTY_CELL = 0


class Board:
    """Row-major colour grid with cloning and cell access helpers."""

    def __init__(self, width, height, cells):
        self.width = width
        self.height = height
        self.cells = list(cells)

    def clone(self):
        return Board(self.width, self.height, self.cells)

    def index(self, x, y):
        return y * self.width + x

    def get(self, x, y):
        if x < 0 or y < 0 or x >= self.width or y >= self.height:
            return EMPTY_CELL
        return self.cells[self.index(x, y)]

    def put(self, x, y, value):
        if 0 <= x < self.width and 0 <= y < self.height:
            self.cells[self.index(x, y)] = value

    def swap(self, x1, y1, x2, y2):
        first = self.index(x1, y1)
        second = self.index(x2, y2)
        self.cells[first], self.cells[second] = self.cells[second], self.cells[first]


def build_board(width, height, cells):
    """Validate dimensions and colours, returning (board, error)."""
    if width < MIN_SIZE or width > MAX_SIZE:
        return None, "BAD_ARG"
    if height < MIN_SIZE or height > MAX_SIZE:
        return None, "BAD_ARG"
    if len(cells) != width * height:
        return None, "SYNTAX"
    for value in cells:
        if value < 1 or value > COLOR_COUNT:
            return None, "BAD_ARG"
    return Board(width, height, cells), None


def match_mask(board):
    """Return a boolean mask marking every cell in a run of three or more."""
    marked = [False] * (board.width * board.height)
    for y in range(board.height):
        x = 0
        while x < board.width:
            value = board.get(x, y)
            end = x + 1
            while end < board.width and board.get(end, y) == value:
                end += 1
            if value != EMPTY_CELL and end - x >= 3:
                for pos in range(x, end):
                    marked[y * board.width + pos] = True
            x = end
    for x in range(board.width):
        y = 0
        while y < board.height:
            value = board.get(x, y)
            end = y + 1
            while end < board.height and board.get(x, end) == value:
                end += 1
            if value != EMPTY_CELL and end - y >= 3:
                for pos in range(y, end):
                    marked[pos * board.width + x] = True
            y = end
    return marked


def has_match(board):
    """Tell whether the board currently contains any legal run."""
    return any(match_mask(board))


def clear_matches(board):
    """Clear all matched cells in place and return the number removed."""
    marked = match_mask(board)
    removed = 0
    for index, hit in enumerate(marked):
        if hit:
            board.cells[index] = EMPTY_CELL
            removed += 1
    return removed


def apply_gravity(board):
    """Compact each column downward, filling the top with empty cells."""
    for x in range(board.width):
        column = []
        for y in range(board.height):
            value = board.get(x, y)
            if value != EMPTY_CELL:
                column.append(value)
        missing = board.height - len(column)
        for y in range(board.height):
            board.put(x, y, EMPTY_CELL if y < missing else column[y - missing])
