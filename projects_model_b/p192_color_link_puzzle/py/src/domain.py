"""Board entities, deterministic layout, and colour-component helpers."""

MIN_DIM = 4
MAX_DIM = 8
MIN_LEVEL = 1
MAX_LEVEL = 5
MIN_COLORS = 2
MAX_COLORS = 4


class Board:
    """Mutable puzzle state with an integer colour grid (0 means cleared)."""

    def __init__(self, rows, cols, level, colors):
        self.rows = rows
        self.cols = cols
        self.level = level
        self.colors = colors
        self.grid = build_grid(rows, cols, level, colors)
        self.moves = 6 + level * 2
        self.score = 0
        self.combo = 0
        self.prev_color = 0
        self.cleared = 0

    @property
    def target(self):
        return self.level * 220

    def clone(self):
        """Deep-copy the mutable board for journal snapshots."""
        other = Board.__new__(Board)
        other.rows = self.rows
        other.cols = self.cols
        other.level = self.level
        other.colors = self.colors
        other.grid = [row[:] for row in self.grid]
        other.moves = self.moves
        other.score = self.score
        other.combo = self.combo
        other.prev_color = self.prev_color
        other.cleared = self.cleared
        return other

    def in_bounds(self, row, col):
        return 0 <= row < self.rows and 0 <= col < self.cols

    def color_at(self, row, col):
        return self.grid[row][col] if self.in_bounds(row, col) else 0

    def clear_component(self, row, col):
        """Clear the 4-neighbour same-colour component and return its size."""
        color = self.grid[row][col]
        stack = [(row, col)]
        seen = {(row, col)}
        while stack:
            cur_r, cur_c = stack.pop()
            self.grid[cur_r][cur_c] = 0
            for dr, dc in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                nr, nc = cur_r + dr, cur_c + dc
                if (nr, nc) in seen or not self.in_bounds(nr, nc):
                    continue
                if self.grid[nr][nc] == color:
                    seen.add((nr, nc))
                    stack.append((nr, nc))
        return len(seen)

    def empty_count(self):
        return sum(1 for row in self.grid for value in row if value == 0)


class Link:
    """Immutable chain record stored by the registry."""

    def __init__(self, seq, color, size, score, combo):
        self.seq = seq
        self.id = "C" + str(seq)
        self.color = color
        self.size = size
        self.score = score
        self.combo = combo

    def as_dict(self):
        return {
            "id": self.id,
            "seq": self.seq,
            "color": self.color,
            "size": self.size,
            "score": self.score,
            "combo": self.combo,
        }


def build_grid(rows, cols, level, colors):
    """Create a deterministic 2x2-block colour field."""
    return [
        [((row // 2) * 3 + (col // 2) * 5 + level) % colors + 1 for col in range(cols)]
        for row in range(rows)
    ]
