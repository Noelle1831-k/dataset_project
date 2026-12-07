"""Stateful puzzle operations and their command policies."""
from lexer import (InputError, require_exact, reject_args, int_arg, id_arg,
                   parse_kind)
from domain import make_piece, check_invariants, STAGED
from registry import Registry
from journal import JournalLog, Snapshot
from search import run_query
from metrics import evaluate_state, stats_state, format_eval, format_stats


class OperationEngine:
    """Owns board configuration, budget, score, and command handlers."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.initialized = False
        self.rows = 0
        self.cols = 0
        self.budget = 0
        self.remaining = 0
        self.goal = 0
        self.score = 0
        self.moves = 0

    def _ready(self):
        """Guard stateful commands until INIT has established a board."""
        if not self.initialized:
            raise InputError("NO_INIT")

    def init(self, args):
        """Reset the simulation and configure grid, budget, and target."""
        require_exact(args, ("rows", "cols", "budget", "goal"))
        rows = int_arg(args, "rows", 2, 16)
        cols = int_arg(args, "cols", 2, 16)
        budget = int_arg(args, "budget", 1, 500)
        goal = int_arg(args, "goal", 0, 100000)
        self.registry.reset(rows, cols)
        self.journal.reset()
        self.initialized = True
        self.rows, self.cols = rows, cols
        self.budget = self.remaining = budget
        self.goal, self.score, self.moves = goal, 0, 0
        return [f"OK INIT rows={rows} cols={cols} budget={budget} goal={goal}"]

    def add(self, args):
        """Validate and stage a candidate piece."""
        self._ready()
        require_exact(args, ("id", "x", "y", "value", "cost", "kind"))
        piece_id = id_arg(args)
        x = int_arg(args, "x", 0, self.rows - 1)
        y = int_arg(args, "y", 0, self.cols - 1)
        value = int_arg(args, "value", 1, 999)
        cost = int_arg(args, "cost", 1, 200)
        kind = parse_kind(args["kind"])
        piece = make_piece(piece_id, x, y, value, cost, kind)
        check_invariants(piece, self.rows, self.cols)
        self.registry.add(piece)
        self.journal.record("ADD", piece_id, self.moves)
        return [f"OK ADD id={piece_id} x={x} y={y} value={value} cost={cost} "
                f"kind={kind} points={piece.points()} status=STAGED"]

    def play(self, args):
        """Commit one staged move after checking state, cell, and budget."""
        self._ready()
        require_exact(args, ("id",))
        piece_id = id_arg(args)
        piece = self.registry.find(piece_id)
        if piece is None:
            raise InputError("NOT_FOUND")
        if piece.status != STAGED:
            raise InputError("STATE")
        if self.registry.cell_owner(piece.x, piece.y) is not None:
            raise InputError("OCCUPIED")
        if piece.cost > self.remaining:
            raise InputError("BUDGET")
        frame = Snapshot(piece_id, self.remaining, self.score, self.moves)
        self.journal.push(frame)
        self.registry.reserve(piece)
        self.remaining -= piece.cost
        self.score += piece.points()
        self.moves += 1
        piece.played_tick = self.moves
        self.journal.record("PLAY", piece_id, self.moves)
        return [f"OK PLAY id={piece_id} tick={self.moves} score={self.score} "
                f"budget_remaining={self.remaining}"]

    def undo(self, args):
        """Replay the latest rollback frame and restore its board cell."""
        self._ready()
        reject_args(args)
        frame = self.journal.pop()
        if frame is None:
            raise InputError("EMPTY")
        piece = self.registry.find(frame.piece_id)
        if piece is None:
            raise InputError("EMPTY")
        self.registry.release(piece)
        self.remaining = frame.budget_remaining
        self.score = frame.score
        self.moves = frame.moves
        self.journal.record("UNDO", piece.piece_id, self.moves)
        return [f"OK UNDO id={piece.piece_id} tick={self.moves} score={self.score} "
                f"budget_remaining={self.remaining}"]

    def evaluate(self, args):
        """Render the deterministic evaluation metric block."""
        self._ready()
        reject_args(args)
        result = evaluate_state(self)
        return [format_eval(result)]

    def query(self, args):
        """Render filtered, sorted piece rows for the query command."""
        self._ready()
        return run_query(self.registry, args)

    def stats(self, args):
        """Render aggregate statistics over all pieces."""
        self._ready()
        reject_args(args)
        result = stats_state(self)
        return [format_stats(result)]
