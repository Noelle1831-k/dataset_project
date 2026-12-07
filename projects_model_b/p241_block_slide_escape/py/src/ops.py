"""Stateful puzzle operations and policy enforcement."""

from domain import (
    Board, DIRECTIONS, ESCAPED, MAX_BLOCKS, MAX_SIZE, MAX_UNDO, MIN_SIZE,
    in_bounds, snap_to_exit, validate_coord,
)
from journal import Journal
from registry import Registry


class OperationEngine:
    """Coordinates board, block registry and journal for every command."""

    def __init__(self):
        self.board = None
        self.registry = Registry()
        self.journal = Journal()

    def initialize(self, width, height, start, exit_pos):
        """Validate dimensions and endpoints, then start a clean run."""
        if width < MIN_SIZE or width > MAX_SIZE or height < MIN_SIZE or height > MAX_SIZE:
            return "INIT_BOUNDS"
        board = Board(width, height, start, exit_pos)
        if not in_bounds(board, *start) or not in_bounds(board, *exit_pos):
            return "INIT_COORD"
        if start == exit_pos:
            return "INIT_SAME"
        self.board = board
        self.registry = Registry()
        self.journal = Journal()
        return None

    def place(self, row, col):
        """Add a block if the target cell is legal and free."""
        if self.board is None:
            return ("NO_INIT", None)
        if self.board.status == ESCAPED:
            return ("GAME_OVER", None)
        if not in_bounds(self.board, row, col):
            return ("PLACE_BOUNDS", None)
        reason = validate_coord(self.board, row, col)
        if reason is not None:
            return (reason, None)
        if self.registry.at(row, col) is not None:
            return ("PLACE_OCCUPIED", None)
        if self.registry.count() >= MAX_BLOCKS:
            return ("PLACE_LIMIT", None)
        self.journal.record("PLACE", 0, self.board, self.registry)
        block_id = self.registry.add(row, col)
        return (None, block_id)

    def move(self, direction):
        """Move the player, pushing a contiguous chain when necessary."""
        if self.board is None:
            return ("NO_INIT", None)
        if self.board.status == ESCAPED:
            return ("GAME_OVER", None)
        delta = DIRECTIONS.get(direction.upper())
        if delta is None:
            return ("MOVE_ARGS", None)
        board = self.board
        row, col = board.player
        nr, nc = row + delta[0], col + delta[1]
        if not in_bounds(board, nr, nc):
            return ("MOVE_WALL", None)
        first_block = self.registry.at(nr, nc)
        if first_block is None:
            score = 10 + (100 if (nr, nc) == board.exit else 0)
            self.journal.record("MOVE", score, board, self.registry)
            board.player = (nr, nc)
            board.moves += 1
            snap_to_exit(board)
            return (None, {"row": nr, "col": nc, "shifted": 0})

        chain = []
        cr, cc = nr, nc
        while in_bounds(board, cr, cc) and self.registry.at(cr, cc) is not None:
            chain.append(self.registry.at(cr, cc))
            cr += delta[0]
            cc += delta[1]
        if not in_bounds(board, cr, cc):
            return ("MOVE_BLOCKED", None)
        destination = (cr, cc)
        if destination == board.exit:
            return ("MOVE_BLOCKED", None)
        escape_now = (nr, nc) == board.exit
        score = 10 + 5 * len(chain) + (100 if escape_now else 0)
        self.journal.record("MOVE", score, board, self.registry)
        self.registry.move_chain(chain, delta[0], delta[1])
        board.player = (nr, nc)
        board.moves += 1
        board.pushes += 1
        board.shifts += len(chain)
        snap_to_exit(board)
        return (None, {"row": nr, "col": nc, "shifted": len(chain)})

    def undo(self, count):
        """Restore an earlier snapshot and keep undo counters cumulative."""
        if self.board is None:
            return ("NO_INIT", None)
        result = self.journal.rewind(count)
        if result is None:
            return ("UNDO_EMPTY", None)
        snapshot, actual = result
        prior_undos = self.board.undos
        self.board = snapshot["board"].clone()
        self.registry.restore(snapshot["registry"])
        self.board.undos = prior_undos + actual
        return (None, actual)
