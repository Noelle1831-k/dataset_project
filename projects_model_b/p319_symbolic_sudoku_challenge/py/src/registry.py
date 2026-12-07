"""Indexed 9x9 cell repository and aggregate conflict counters."""

from domain import EMPTY, SIZE, SYMBOLS, box_of, index_of


class Registry:
    """Stores the grid and maintains row/column/box symbol indexes."""

    def __init__(self):
        self.grid = [EMPTY] * (SIZE * SIZE)
        self.givens = [False] * (SIZE * SIZE)
        self.row_counts = [[0] * 10 for _ in range(SIZE)]
        self.col_counts = [[0] * 10 for _ in range(SIZE)]
        self.box_counts = [[0] * 10 for _ in range(SIZE)]

    def load_cells(self, cells):
        """Install a fresh clue layout and rebuild every index."""
        self.grid = [EMPTY] * (SIZE * SIZE)
        self.givens = [False] * (SIZE * SIZE)
        for cell in cells:
            idx = index_of(cell.row, cell.col)
            self.grid[idx] = cell.value
            self.givens[idx] = cell.given
        self._rebuild()

    def restore_grid(self, grid):
        """Restore a snapshot grid while preserving the original givens."""
        self.grid = list(grid)
        self._rebuild()

    def _rebuild(self):
        self.row_counts = [[0] * 10 for _ in range(SIZE)]
        self.col_counts = [[0] * 10 for _ in range(SIZE)]
        self.box_counts = [[0] * 10 for _ in range(SIZE)]
        for idx, value in enumerate(self.grid):
            if value != EMPTY:
                self._adjust(idx, value, 1)

    def _adjust(self, idx, value, delta):
        row, col = idx // SIZE, idx % SIZE
        box = box_of(row + 1, col + 1)
        self.row_counts[row][value] += delta
        self.col_counts[col][value] += delta
        self.box_counts[box][value] += delta

    def assign(self, row, col, value):
        """Write a value and update all three symbol indexes."""
        idx = index_of(row, col)
        self.grid[idx] = value
        self._adjust(idx, value, 1)

    def clear(self, row, col):
        """Erase a value and update all three symbol indexes."""
        idx = index_of(row, col)
        value = self.grid[idx]
        if value != EMPTY:
            self._adjust(idx, value, -1)
        self.grid[idx] = EMPTY

    def value_at(self, row, col):
        return self.grid[index_of(row, col)]

    def is_given(self, row, col):
        return self.givens[index_of(row, col)]

    def occupied(self, row, col):
        return self.grid[index_of(row, col)] != EMPTY

    def would_conflict(self, row, col, value):
        box = box_of(row, col)
        return (self.row_counts[row - 1][value] > 0 or
                self.col_counts[col - 1][value] > 0 or
                self.box_counts[box][value] > 0)

    def candidate_values(self, row, col):
        """Return glyphs absent from the cell's row, column and box."""
        result = []
        for value in SYMBOLS:
            if not self.would_conflict(row, col, value):
                result.append(value)
        return result

    def filled(self):
        """Count occupied cells, including immutable givens."""
        return sum(1 for value in self.grid if value != EMPTY)

    def conflict_units(self):
        """Count duplicate extras across all rows, columns and boxes."""
        total = 0
        for counts in self.row_counts + self.col_counts + self.box_counts:
            for value in SYMBOLS:
                if counts[value] > 1:
                    total += counts[value] - 1
        return total
