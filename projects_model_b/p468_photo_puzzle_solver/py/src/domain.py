"""Domain values and piece invariants for the puzzle board."""
from dataclasses import dataclass

SLOT_FIT = 120
ROT_FIT = 80
HINT_COST = 10
STATES = ("pending", "placed", "solved", "aligned", "twisted", "misplaced")


@dataclass
class Piece:
    """A puzzle piece and its current board placement."""
    id: str
    cat: str
    target_slot: int
    target_rot: int
    slot: int = 0
    rot: int = 0
    hints: int = 0
    moves: int = 0
    turns: int = 0

    def fit(self):
        """Return integer alignment points, from 0 to 200."""
        return (SLOT_FIT if self.slot == self.target_slot else 0) + (
            ROT_FIT if self.rot == self.target_rot else 0
        )

    def state(self):
        """Classify the piece against its target."""
        if self.slot == 0:
            return "pending"
        if self.slot == self.target_slot and self.rot == self.target_rot:
            return "solved"
        if self.slot == self.target_slot:
            return "aligned"
        if self.rot == self.target_rot:
            return "twisted"
        return "misplaced"

    def score(self):
        """Apply hint cost without allowing a negative contribution."""
        return max(0, self.fit() - HINT_COST * self.hints)


def make_piece(pid, cat, target_slot, target_rot):
    """Build a registered, unplaced piece."""
    return Piece(pid, cat, target_slot, target_rot, 0, 0, 0, 0, 0)
