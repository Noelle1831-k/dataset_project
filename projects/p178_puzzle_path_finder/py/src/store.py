"""Core board state, indexing, and session counters."""

from parser import in_bounds


class State:
    """Mutable simulation state shared by every command handler."""

    def __init__(self):
        self.active = False
        self.width = 0
        self.height = 0
        self.start = (0, 0)
        self.goal = (0, 0)
        self.pos = (0, 0)
        self.walls = []
        self.arrows = []
        self.arrow_count = 0
        self.wall_count = 0
        self.moves = 0
        self.won = False
        self.history = []
        self.commands = 0
        self.valid = 0
        self.errors = 0
        self.levels = 0
        self.places = 0
        self.rotates = 0
        self.steps = 0
        self.undos = 0
        self.wins = 0

    def reset(self, width, height, sx, sy, gx, gy, wall_pairs):
        """Install a fresh level while retaining session counters."""
        self.active = True
        self.width = width
        self.height = height
        self.start = (sx, sy)
        self.goal = (gx, gy)
        self.pos = (sx, sy)
        self.walls = [[False for _ in range(width)] for _ in range(height)]
        self.arrows = [[None for _ in range(width)] for _ in range(height)]
        self.arrow_count = 0
        self.wall_count = len(wall_pairs)
        self.moves = 0
        self.won = False
        self.history = []
        for wx, wy in wall_pairs:
            self.walls[wy][wx] = True

    def in_bounds(self, x, y):
        """Board-relative bounds check using zero-based indices."""
        return x >= 0 and x < self.width and y >= 0 and y < self.height

    def wall_at(self, x, y):
        """Return whether the cell contains a wall."""
        if not self.in_bounds(x, y):
            return True
        return self.walls[y][x]

    def arrow_at(self, x, y):
        """Return the arrow character at a cell, or None."""
        if not self.in_bounds(x, y):
            return None
        return self.arrows[y][x]

    def set_arrow(self, x, y, direction):
        """Update the arrow grid and keep the derived count consistent."""
        if not self.in_bounds(x, y):
            return
        old = self.arrows[y][x]
        if old is not None and direction is None:
            self.arrow_count -= 1
        elif old is None and direction is not None:
            self.arrow_count += 1
        self.arrows[y][x] = direction

    def is_goal(self, x, y):
        """Compare a cell against the goal coordinate."""
        return x == self.goal[0] and y == self.goal[1]

    def coord_inside(self, x, y):
        """Validate one-based user coordinates against board dimensions."""
        return in_bounds(self.width, self.height, x, y)
