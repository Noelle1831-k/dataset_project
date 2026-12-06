"""Puzzle entity storage and deterministic initial-state generation."""

MAX_SIDE = 8
MAX_CELLS = 36
LCG_MOD = 2147483647
LCG_MULT = 48271


class Puzzle:
    """A photo puzzle: slots map positions to pieces, rotations map pieces to angles."""

    def __init__(self, puzzle_id, category, rows, cols, seed):
        self.puzzle_id = puzzle_id
        self.category = category
        self.rows = rows
        self.cols = cols
        self.n = rows * cols
        self.slots = list(range(self.n))
        self.rotations = [0] * self.n
        self.history = []
        state = (seed % LCG_MOD) + 1
        for i in range(self.n - 1, 0, -1):
            state = (state * LCG_MULT) % LCG_MOD
            j = state % (i + 1)
            self.slots[i], self.slots[j] = self.slots[j], self.slots[i]
        for piece in range(self.n):
            state = (state * LCG_MULT) % LCG_MOD
            self.rotations[piece] = (state % 4) * 90
        if self.n > 1 and self.is_identity():
            self.slots[0], self.slots[1] = self.slots[1], self.slots[0]

    def is_identity(self):
        """True when every piece is at its target slot with no rotation."""
        for slot, piece in enumerate(self.slots):
            if piece != slot or self.rotations[piece] != 0:
                return False
        return True

    def copy_slots(self):
        return list(self.slots)

    def copy_rotations(self):
        return list(self.rotations)


class Store:
    """Dictionary-backed collection with a secondary category query."""

    def __init__(self):
        self.puzzles = {}

    def exists(self, puzzle_id):
        return puzzle_id in self.puzzles

    def add(self, puzzle):
        if puzzle.puzzle_id in self.puzzles:
            return False
        self.puzzles[puzzle.puzzle_id] = puzzle
        return True

    def get(self, puzzle_id):
        return self.puzzles.get(puzzle_id)

    def all(self):
        return [self.puzzles[key] for key in sorted(self.puzzles)]

    def categories(self):
        return sorted({p.category for p in self.puzzles.values()})

    def count(self):
        return len(self.puzzles)
