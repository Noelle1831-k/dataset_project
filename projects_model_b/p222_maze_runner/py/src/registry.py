"""Indexed repository for the active board, runner state and counters."""

from domain import OPEN, STAR, WALL, build_grid, in_bounds


class Registry:
    """Mutable board repository with lookup helpers and aggregate counters."""

    def __init__(self):
        self.ready = False
        self.level = 0
        self.rows = 0
        self.cols = 0
        self.grid = []
        self.wall_total = 0
        self.star_total = 0
        self.remaining = []
        self.row = 0
        self.col = 0
        self.steps = 0
        self.stars = 0
        self.finished = False
        self.moves = 0
        self.collects = 0
        self.undos = 0
        self.collected_distances = []

    def reset(self, level, rows, cols):
        """Rebuild the board and zero every progress counter."""
        self.ready = True
        self.level = level
        self.rows = rows
        self.cols = cols
        self.grid = build_grid(level, rows, cols)
        self.wall_total = 0
        self.remaining = []
        for row in range(rows):
            for col in range(cols):
                if self.grid[row][col] == WALL:
                    self.wall_total += 1
                elif self.grid[row][col] == STAR:
                    self.remaining.append((row, col))
        self.star_total = len(self.remaining)
        self.row = 0
        self.col = 0
        self.steps = 0
        self.stars = 0
        self.finished = False
        self.moves = 0
        self.collects = 0
        self.undos = 0
        self.collected_distances = []

    def is_wall(self, row, col):
        """Wall lookup with an out-of-board guard."""
        if not self.ready or not in_bounds(self.rows, self.cols, row, col):
            return False
        return self.grid[row][col] == WALL

    def kind_at(self, row, col):
        """Return the raw terrain kind, or None off-board."""
        if not self.ready or not in_bounds(self.rows, self.cols, row, col):
            return None
        return self.grid[row][col]

    def has_star(self, row, col):
        """True while the cell still holds an uncollected star."""
        return (row, col) in self.remaining

    def take_star(self, row, col):
        """Remove one star from the remaining index, reporting success."""
        if (row, col) not in self.remaining:
            return False
        self.remaining.remove((row, col))
        return True

    def put_star(self, row, col):
        """Re-index a star during journal rollback."""
        if (row, col) not in self.remaining:
            self.remaining.append((row, col))
        self.remaining.sort()

    def remaining_open(self):
        """Count open terrain cells for reporting."""
        total = 0
        for row in range(self.rows):
            for col in range(self.cols):
                if self.grid[row][col] == OPEN:
                    total += 1
        return total
