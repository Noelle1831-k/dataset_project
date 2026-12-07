"""Grid container, numeric state and breadth-first distance field."""

from collections import deque

from parser import OPEN, WALL, STAR, EXIT, DIRS

MAX_DIM = 60
UNREACHABLE = -1


class Game:
    def __init__(self):
        self.inited = False
        self.level = 1
        self.rows = 0
        self.cols = 0
        self.pr = 0
        self.pc = 0
        self.score = 0
        self.ticks = 0
        self.moves = 0
        self.blocked = 0
        self.tot_ticks = 0
        self.tot_moves = 0
        self.tot_blocked = 0
        self.tot_stars = 0
        self.stars = 0
        self.completed = False
        self.grid = []

    def index(self, r, c):
        return r * self.cols + c

    def in_bounds(self, r, c):
        return 0 <= r < self.rows and 0 <= c < self.cols

    def cell(self, r, c):
        if not self.in_bounds(r, c):
            return WALL
        return self.grid[self.index(r, c)]

    def put(self, r, c, kind):
        if self.in_bounds(r, c):
            self.grid[self.index(r, c)] = kind

    def reset_level(self, rows, cols):
        self.rows = rows
        self.cols = cols
        self.grid = [OPEN] * (rows * cols)
        self.put(rows - 1, cols - 1, EXIT)
        self.pr = 0
        self.pc = 0
        self.ticks = 0
        self.moves = 0
        self.blocked = 0
        self.stars = 0
        self.completed = False

    def count_stars(self):
        total = 0
        for kind in self.grid:
            if kind == STAR:
                total += 1
        return total

    def exit_pos(self):
        for r in range(self.rows):
            for c in range(self.cols):
                if self.grid[self.index(r, c)] == EXIT:
                    return (r, c)
        return (-1, -1)

    def distances(self):
        field = [UNREACHABLE] * (self.rows * self.cols)
        field[self.index(self.pr, self.pc)] = 0
        queue = deque([(self.pr, self.pc)])
        while queue:
            r, c = queue.popleft()
            base = field[self.index(r, c)]
            for dr, dc in DIRS.values():
                nr = r + dr
                nc = c + dc
                if not self.in_bounds(nr, nc):
                    continue
                pos = self.index(nr, nc)
                if field[pos] != UNREACHABLE or self.grid[pos] == WALL:
                    continue
                field[pos] = base + 1
                queue.append((nr, nc))
        return field
