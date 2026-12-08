"""Indexed board repository, snapshots and aggregate game counters."""
from domain import Board, STATUS_ACTIVE


class Repository:
    """Own the active board plus mutable score and turn counters."""

    __slots__ = (
        "board", "moves_left", "target", "score", "cleared",
        "max_combo", "status",
    )

    def __init__(self):
        self.board = None
        self.moves_left = 0
        self.target = 0
        self.score = 0
        self.cleared = 0
        self.max_combo = 0
        self.status = STATUS_ACTIVE

    def reset(self, size, colors, moves, target, seed):
        """Create a fresh stabilized board and zero every counter."""
        self.board = Board(size, colors, seed)
        self.moves_left = moves
        self.target = target
        self.score = 0
        self.cleared = 0
        self.max_combo = 0
        self.status = STATUS_ACTIVE

    def has_game(self):
        """Report whether INIT has installed an active repository."""
        return self.board is not None

    def in_bounds(self, row, col):
        """Test coordinates against the square board."""
        return 0 <= row < self.board.size and 0 <= col < self.board.size

    def adjacent(self, r1, c1, r2, c2):
        """Test orthogonal adjacency without accepting the same cell."""
        return abs(r1 - r2) + abs(c1 - c2) == 1

    def adopt_board(self, board):
        """Install a validated trial board as the active board."""
        self.board = board

    def snapshot(self):
        """Capture all state needed to replay the previous turn."""
        return {
            "grid": list(self.board.grid),
            "rng_state": self.board.rng.state,
            "size": self.board.size,
            "colors": self.board.colors,
            "moves_left": self.moves_left,
            "target": self.target,
            "score": self.score,
            "cleared": self.cleared,
            "max_combo": self.max_combo,
            "status": self.status,
        }

    def restore(self, state):
        """Restore a snapshot into the active repository."""
        board = object.__new__(Board)
        board.size = state["size"]
        board.colors = state["colors"]
        board.grid = list(state["grid"])
        board.rng = type(self.board.rng)(state["rng_state"])
        self.board = board
        self.moves_left = state["moves_left"]
        self.target = state["target"]
        self.score = state["score"]
        self.cleared = state["cleared"]
        self.max_combo = state["max_combo"]
        self.status = state["status"]

    def color_counts(self):
        """Count each palette color in row-major order."""
        counts = [0] * self.board.colors
        for value in self.board.grid:
            counts[value] += 1
        return counts

    def cells_for_color(self, color):
        """Return matching coordinates sorted by row then column."""
        cells = []
        for row in range(self.board.size):
            for col in range(self.board.size):
                if self.board.grid[row * self.board.size + col] == color:
                    cells.append((row, col))
        return cells

    def summary_state(self):
        """Return the compact state tuple used by report headers."""
        return (
            self.status,
            self.board.size,
            self.board.colors,
            self.moves_left,
            self.score,
            self.cleared,
            self.target,
        )
