"""Domain entities, status constants and integer scoring invariants."""
from dataclasses import dataclass

STATUS_ACTIVE = "active"
STATUS_COMPLETE = "complete"
DIFFICULTIES = (1, 2, 3, 4, 5)
MIN_PIECES = 4
MAX_PIECES = 1000


@dataclass
class Board:
    """A mutable puzzle board with monotone counters."""

    board_id: str
    difficulty: int
    pieces: int
    placed: int = 0
    moves: int = 0
    elapsed: int = 0
    hints: int = 0

    def status(self):
        """Return the completion status derived from placed pieces."""
        return STATUS_COMPLETE if self.placed >= self.pieces else STATUS_ACTIVE

    def score(self):
        """Return the non-negative integer completion score."""
        if self.status() != STATUS_COMPLETE:
            return 0
        base = self.pieces * 100 + self.difficulty * 50
        penalty = self.elapsed * 2 + self.moves * 3 + self.hints * 25
        return max(0, base - penalty)

    def progress_bp(self):
        """Return solved fraction in basis points using floor division."""
        if self.pieces <= 0:
            return 0
        return (self.placed * 10000) // self.pieces

    def clone(self):
        """Return an independent copy used by journal snapshots."""
        return Board(self.board_id, self.difficulty, self.pieces,
                     self.placed, self.moves, self.elapsed, self.hints)


def make_board(board_id, difficulty, pieces):
    """Build a validated active board or raise a stable domain error."""
    if difficulty not in DIFFICULTIES:
        raise ValueError("RANGE")
    if pieces < MIN_PIECES or pieces > MAX_PIECES:
        raise ValueError("RANGE")
    return Board(board_id, difficulty, pieces)
