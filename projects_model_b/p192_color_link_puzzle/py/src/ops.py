"""Stateful link operations and policy thresholds."""

from domain import Board
from journal import Journal
from registry import Registry
from lexer import LexError


class OperationEngine:
    """Owns the active board, registry and undo journal."""

    def __init__(self):
        self.board = None
        self.registry = Registry()
        self.journal = Journal()

    def start(self, rows, cols, level, colors):
        self.board = Board(rows, cols, level, colors)
        self.registry = Registry()
        self.journal = Journal()
        return self.board

    def require_board(self):
        if self.board is None:
            raise LexError("STATE")
        return self.board

    def link(self, r1, c1, r2, c2):
        board = self.require_board()
        if board.moves <= 0:
            raise LexError("LIMIT")
        if not board.in_bounds(r1, c1) or not board.in_bounds(r2, c2):
            raise LexError("BOUNDS")
        color = board.color_at(r1, c1)
        if color == 0 or color != board.color_at(r2, c2):
            raise LexError("COLOR")
        if abs(r1 - r2) + abs(c1 - c2) != 1:
            raise LexError("ADJ")

        snapshot = board.clone()
        old_score = board.score
        new_combo = board.combo + 1 if board.prev_color == color else 1
        size = board.clear_component(r1, c1)
        gain = (30 + board.level * 8 + size * 10 + (board.colors - color) * 3) * new_combo

        link = self.registry.add(color, size, gain, new_combo)
        self.journal.record(snapshot, link.id)
        board.score += gain
        board.moves -= 1
        board.combo = new_combo
        board.prev_color = color
        board.cleared += size
        return {
            "id": link.id,
            "color": color,
            "size": size,
            "combo": new_combo,
            "gain": gain,
            "score": board.score,
            "moves": board.moves,
            "crossed": old_score < board.target <= board.score,
            "target": board.target,
        }

    def undo(self, count):
        self.require_board()
        if count > self.journal.depth():
            raise LexError("EMPTY")
        for _ in range(count):
            self.board = self.journal.replay(self.registry)
        return {
            "count": count,
            "depth": self.journal.depth(),
            "score": self.board.score,
            "moves": self.board.moves,
        }
