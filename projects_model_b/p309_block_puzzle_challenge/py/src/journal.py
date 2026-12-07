"""Placement checkpoint log and newest-first rollback replay."""

from dataclasses import dataclass


@dataclass
class Snapshot:
    """A complete restorable image of a run before one placement."""

    run_id: int
    board: list
    score: int
    lines: int
    moves: int
    combo: int
    status: str
    hand: list
    next_index: int
    move_scores: list


class Journal:
    """Bounded stack of placement checkpoints for the current session."""

    def __init__(self, limit=80):
        self.stack = []
        self.limit = limit

    def reset(self):
        """Drop all checkpoints when a new run begins."""
        self.stack = []

    def capture(self, run):
        """Record an immutable board/hand image before mutation."""
        board = [row[:] for row in run.board]
        snapshot = Snapshot(run.run_id, board, run.score, run.lines, run.moves,
                            run.combo, run.status, list(run.hand),
                            run.next_index, list(run.move_scores))
        self.stack.append(snapshot)
        if len(self.stack) > self.limit:
            self.stack.pop(0)

    def rollback(self, run, count):
        """Restore up to count checkpoints and report how many were applied."""
        applied = 0
        while applied < count and self.stack:
            snap = self.stack.pop()
            if snap.run_id != run.run_id:
                continue
            run.board = [row[:] for row in snap.board]
            run.score = snap.score
            run.lines = snap.lines
            run.moves = snap.moves
            run.combo = snap.combo
            run.status = snap.status
            run.hand = list(snap.hand)
            run.next_index = snap.next_index
            run.move_scores = list(snap.move_scores)
            applied += 1
        return applied

    def depth(self):
        """Expose the number of available undo checkpoints."""
        return len(self.stack)
