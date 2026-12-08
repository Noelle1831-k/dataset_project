"""Domain entities, match rules, and state invariants for Puzzle Blast."""

from dataclasses import dataclass, field

LCG_A = 1103515245
LCG_C = 12345
LCG_MASK = 0x7FFFFFFF


def next_rand(rng):
    """Advance one canonical 31-bit linear congruential step."""
    return (rng * LCG_A + LCG_C) & LCG_MASK


def level_for(score):
    """Levels grow every 500 integer points, beginning at level one."""
    return score // 500 + 1


@dataclass
class GameState:
    """Complete mutable game snapshot; board cells are 1-based color ids."""
    width: int
    height: int
    colors: int
    seed: int
    rng: int
    board: list
    score: int = 0
    moves: int = 0
    total_cleared: int = 0
    max_cascade: int = 0
    gains: list = field(default_factory=list)
    cleared: dict = field(default_factory=dict)

    def clone(self):
        """Return a deep-enough copy suitable for the rollback journal."""
        return GameState(
            self.width, self.height, self.colors, self.seed, self.rng,
            [row[:] for row in self.board], self.score, self.moves,
            self.total_cleared, self.max_cascade, self.gains[:],
            self.cleared.copy(),
        )


def find_matches(board, width, height):
    """Collect the union of all horizontal and vertical runs of length three."""
    marked = set()
    for y in range(height):
        start = 0
        while start < width:
            color = board[y][start]
            end = start + 1
            while end < width and board[y][end] == color:
                end += 1
            if end - start >= 3:
                for x in range(start, end):
                    marked.add((x, y))
            start = end
    for x in range(width):
        start = 0
        while start < height:
            color = board[start][x]
            end = start + 1
            while end < height and board[end][x] == color:
                end += 1
            if end - start >= 3:
                for y in range(start, end):
                    marked.add((x, y))
            start = end
    return marked


def valid_color(value, colors):
    """Return true when a color id belongs to the configured palette."""
    return 1 <= value <= colors
