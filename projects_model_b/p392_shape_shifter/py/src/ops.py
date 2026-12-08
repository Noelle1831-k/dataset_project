"""Stateful puzzle operations, capacity policy and alert thresholds."""

from domain import DomainError, Puzzle, build_piece, capacity
from journal import JournalLog
from registry import Registry


class OperationEngine:
    """Coordinates the target board, piece registry and history."""

    def __init__(self):
        self.initialized = False
        self.puzzle = None
        self.registry = Registry()
        self.journal = JournalLog()

    def require_board(self):
        """Guard every board-dependent command."""
        if not self.initialized or self.puzzle is None:
            raise DomainError("NO_PUZZLE")

    def init(self, rows, cols, cells):
        """Install a fresh board after full pattern validation."""
        puzzle = Puzzle(rows, cols, cells)
        self.puzzle = puzzle
        self.registry = Registry()
        self.journal.reset()
        self.initialized = True
        return puzzle

    def snapshot(self):
        """Capture a deep state value suitable for later restoration."""
        return {
            "puzzle": self.puzzle.clone(),
            "registry": self.registry.clone(),
            "initialized": self.initialized,
        }

    def restore(self, snapshot):
        """Replace live state from a captured snapshot."""
        self.puzzle = snapshot["puzzle"].clone()
        self.registry = snapshot["registry"].clone()
        self.initialized = snapshot["initialized"]

    def capture_history(self):
        """Record the pre-mutation state exactly once."""
        self.journal.capture(self.snapshot())

    def place(self, ident, shape, x, y, rot):
        """Validate and add a tile without collisions."""
        self.require_board()
        piece = build_piece(ident, shape, x, y, rot, self.puzzle)
        if self.registry.size() >= capacity(self.puzzle):
            raise DomainError("CAPACITY")
        if self.registry.contains(ident):
            raise DomainError("DUP")
        if self.registry.owner_at(x, y) is not None:
            raise DomainError("COLLISION")
        self.capture_history()
        self.registry.add(piece)
        return piece

    def shift(self, ident, x, y, rot):
        """Move and rotate an existing tile with collision checks."""
        self.require_board()
        if not self.registry.contains(ident):
            raise DomainError("NOT_FOUND")
        piece = build_piece(ident, self.registry.get(ident).shape, x, y, rot, self.puzzle)
        if self.registry.owner_at(x, y, ignore=ident) is not None:
            raise DomainError("COLLISION")
        self.capture_history()
        self.registry.replace(piece)
        return piece

    def remove(self, ident):
        """Delete a registered tile after recording history."""
        self.require_board()
        if not self.registry.contains(ident):
            raise DomainError("NOT_FOUND")
        self.capture_history()
        return self.registry.remove(ident)

    def undo(self, steps):
        """Restore a previous snapshot and report the frame count."""
        self.require_board()
        snapshot = self.journal.undo(steps)
        self.restore(snapshot)
        return steps

    def alert(self, fit_bp):
        """Expose a deterministic policy alert for the current board."""
        if self.registry.size() >= capacity(self.puzzle):
            return "CAPACITY"
        if self.registry.size() > 0 and fit_bp < 2500:
            return "LOW_FIT"
        return "NONE"
