"""Stateful tile operations with policy grading and threshold checks."""
from domain import build_piece, evaluate_fit, grade_of, snapshot
from lexer import read_edges, read_int, stray_key

REGISTER_KEYS = frozenset(("id", "row", "col", "edges"))
PLACE_KEYS = frozenset(("id", "rot"))
ROTATE_KEYS = frozenset(("id", "steps"))
REMOVE_KEYS = frozenset(("id",))
ROLLBACK_KEYS = frozenset(("k",))
STRONG_FIT = 75
PERFECT_FIT = 100


class OperationEngine:
    """Applies validated commands to the repository and journals before-images."""

    def __init__(self, repo, journal):
        self.repo = repo
        self.journal = journal

    def register(self, cmd):
        """Create a tile; slots and ids stay unique."""
        if stray_key(cmd, REGISTER_KEYS):
            return "BAD_ARG", None
        pid, err = read_int(cmd, "id", 1, 9999)
        if err is None:
            row, err = read_int(cmd, "row", 0, 49)
        if err is None:
            col, err = read_int(cmd, "col", 0, 49)
        if err is None:
            edges, err = read_edges(cmd, "edges")
        if err is not None:
            return err, None
        piece = build_piece(pid, row, col, edges)
        code = self.repo.add(piece)
        if code is not None:
            return code, None
        return None, {"id": pid, "row": row, "col": col}

    def place(self, cmd):
        """Put an idle tile on the board and score its edge contacts."""
        if stray_key(cmd, PLACE_KEYS):
            return "BAD_ARG", None
        pid, err = read_int(cmd, "id", 1, 9999)
        if err is None:
            rot, err = read_int(cmd, "rot", 0, 3, default=0)
        if err is not None:
            return err, None
        piece = self.repo.get(pid)
        if piece is None:
            return "UNKNOWN_ID", None
        if piece.placed:
            return "ALREADY_PLACED", None
        self.journal.record(pid, snapshot(piece))
        piece.rot = rot
        self.repo.mark(piece, True)
        piece.fit = evaluate_fit(piece, self.repo.lookup())
        return None, self._status(piece)

    def rotate(self, cmd):
        """Advance a placed tile by 1..3 quarter turns and rescore."""
        if stray_key(cmd, ROTATE_KEYS):
            return "BAD_ARG", None
        pid, err = read_int(cmd, "id", 1, 9999)
        if err is None:
            steps, err = read_int(cmd, "steps", 1, 3)
        if err is not None:
            return err, None
        piece = self.repo.get(pid)
        if piece is None:
            return "UNKNOWN_ID", None
        if not piece.placed:
            return "NOT_PLACED", None
        self.journal.record(pid, snapshot(piece))
        piece.rot = (piece.rot + steps) % 4
        piece.fit = evaluate_fit(piece, self.repo.lookup())
        return None, self._status(piece)

    def remove(self, cmd):
        """Lift a placed tile off the board."""
        if stray_key(cmd, REMOVE_KEYS):
            return "BAD_ARG", None
        pid, err = read_int(cmd, "id", 1, 9999)
        if err is not None:
            return err, None
        piece = self.repo.get(pid)
        if piece is None:
            return "UNKNOWN_ID", None
        if not piece.placed:
            return "NOT_PLACED", None
        self.journal.record(pid, snapshot(piece))
        self.repo.mark(piece, False)
        piece.fit = 0
        return None, {"id": pid}

    def rollback(self, cmd):
        """Undo the newest k journalled mutations."""
        if stray_key(cmd, ROLLBACK_KEYS):
            return "BAD_ARG", None
        count, err = read_int(cmd, "k", 1, 256)
        if err is not None:
            return err, None
        available = self.journal.size()
        if available == 0:
            return "NO_HISTORY", None
        applied = self.journal.undo(self.repo, count)
        return None, {"applied": applied, "remaining": self.journal.size()}

    def _status(self, piece):
        """Policy payload shared by PLACE and ROTATE."""
        return {
            "id": piece.pid,
            "rot": piece.rot,
            "fit": piece.fit,
            "grade": grade_of(piece.fit),
            "strong": piece.fit >= STRONG_FIT,
            "perfect": piece.fit == PERFECT_FIT,
        }
