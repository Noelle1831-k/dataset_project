"""Stateful jigsaw operations, policy checks and completion alerts."""
from domain import make_board
from lexer import ProtocolError
from metrics import render_board


class OperationEngine:
    """Apply validated mutations and emit deterministic response lines."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, board_id, difficulty, pieces):
        """Create a fresh board after duplicate and domain validation."""
        if self.registry.get(board_id) is not None:
            raise ProtocolError("DUPLICATE")
        try:
            board = make_board(board_id, difficulty, pieces)
        except ValueError:
            raise ProtocolError("RANGE")
        self.journal.capture(self.registry)
        self.registry.add(board)
        return ["OK REGISTER id=%s pieces=%d difficulty=%d" %
                (board_id, pieces, difficulty)]

    def update(self, board_id, fields):
        """Raise monotone counters, re-score and report completion once."""
        board = self.registry.get(board_id)
        if board is None:
            raise ProtocolError("NOT_FOUND")
        if "placed" in fields and fields["placed"] > board.pieces:
            raise ProtocolError("RANGE")
        for key, value in fields.items():
            if value < getattr(board, key):
                raise ProtocolError("RANGE")
        was_complete = board.status() == "complete"
        self.journal.capture(self.registry)
        for key, value in fields.items():
            setattr(board, key, value)
        lines = [render_board(board)]
        if board.status() == "complete" and not was_complete:
            lines.append("ALERT id=%s code=COMPLETE" % board_id)
        return lines

    def remove(self, board_id):
        """Delete a live board while retaining a rollback snapshot."""
        if self.registry.get(board_id) is None:
            raise ProtocolError("NOT_FOUND")
        self.journal.capture(self.registry)
        self.registry.remove(board_id)
        return ["OK REMOVE id=%s" % board_id]

    def rollback(self, steps):
        """Restore state from the journal, rejecting impossible depths."""
        try:
            applied = self.journal.rollback(self.registry, steps)
        except ValueError:
            raise ProtocolError("RANGE")
        return ["OK ROLLBACK steps=%d" % applied]
