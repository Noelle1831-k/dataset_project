"""Board state container for the lights puzzle."""

MIN_DIM = 1
MAX_DIM = 6


def dims_ok(rows, cols):
    if rows < MIN_DIM or rows > MAX_DIM:
        return False
    if cols < MIN_DIM or cols > MAX_DIM:
        return False
    return True


class Board:
    def __init__(self):
        self.rows = 0
        self.cols = 0
        self.active = False
        self.cells = []

    def init(self, rows, cols):
        self.rows = rows
        self.cols = cols
        self.active = True
        self.cells = []
        for r in range(rows):
            row = []
            for c in range(cols):
                row.append(0)
            self.cells.append(row)

    def inside(self, r, c):
        return 0 <= r < self.rows and 0 <= c < self.cols

    def get(self, r, c):
        if not self.inside(r, c):
            return -1
        return self.cells[r][c]

    def put(self, r, c, value):
        if value == 0:
            self.cells[r][c] = 0
        else:
            self.cells[r][c] = 1

    def toggle(self, r, c):
        self.cells[r][c] = 1 - self.cells[r][c]

    def press(self, r, c):
        dr = (0, -1, 1, 0, 0)
        dc = (0, 0, 0, -1, 1)
        for k in range(5):
            nr = r + dr[k]
            nc = c + dc[k]
            if self.inside(nr, nc):
                self.toggle(nr, nc)

    def on_count(self):
        total = 0
        for r in range(self.rows):
            for c in range(self.cols):
                total += self.cells[r][c]
        return total

    def copy_cells(self):
        grid = []
        for r in range(self.rows):
            grid.append(list(self.cells[r]))
        return grid
