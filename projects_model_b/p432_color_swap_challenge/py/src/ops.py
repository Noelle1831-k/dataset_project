"""Stateful swap operations, cascade policy and limit enforcement."""

from domain import (
    COLOR_COUNT,
    MAX_SIZE,
    MIN_SIZE,
    apply_gravity,
    build_board,
    clear_matches,
    match_mask,
)


class OperationEngine:
    """Coordinates validated commands against a registry and snapshot log."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def start(self, args):
        """Initialize a new game from INIT's width, height, move, target and cells."""
        if len(args) < 4:
            return False, "SYNTAX"
        width, height, moves, target = args[0], args[1], args[2], args[3]
        if width < MIN_SIZE or width > MAX_SIZE or height < MIN_SIZE or height > MAX_SIZE:
            return False, "BAD_ARG"
        if moves < 1 or moves > 500 or target < 3 or target > 1000:
            return False, "BAD_ARG"
        expected = width * height
        if len(args) != expected + 4:
            return False, "SYNTAX"
        board, error = build_board(width, height, args[4:])
        if error is not None:
            return False, error
        self.registry.start(board, moves, target)
        self.journal.clear()
        return True, {"w": width, "h": height, "moves": moves, "target": target}

    def _valid_coordinates(self, x1, y1, x2, y2):
        board = self.registry.board
        if x1 < 0 or y1 < 0 or x2 < 0 or y2 < 0:
            return False
        if x1 >= board.width or x2 >= board.width:
            return False
        return y1 < board.height and y2 < board.height

    def swap(self, x1, y1, x2, y2):
        """Validate, perform, clear and score one adjacent colour swap."""
        registry = self.registry
        if not registry.has_game():
            return False, "NO_GAME"
        if not registry.active:
            return False, "GAME_OVER"
        registry.attempts += 1
        if not self._valid_coordinates(x1, y1, x2, y2):
            registry.invalid += 1
            return False, "BAD_ARG"
        if abs(x1 - x2) + abs(y1 - y2) != 1:
            registry.invalid += 1
            return False, "NOT_ADJACENT"
        if registry.board.get(x1, y1) == registry.board.get(x2, y2):
            registry.invalid += 1
            return False, "SAME_COLOR"
        snapshot = registry.snapshot()
        registry.board.swap(x1, y1, x2, y2)
        if not self._has_any_match():
            registry.board.swap(x1, y1, x2, y2)
            registry.invalid += 1
            return False, "NO_MATCH"
        self.journal.record(snapshot)
        registry.valid += 1
        chain = 0
        total = 0
        while True:
            removed = clear_matches(registry.board)
            if removed == 0:
                break
            chain += 1
            total += removed
            registry.score += removed * 100 * chain
            apply_gravity(registry.board)
        registry.cleared += total
        registry.max_chain = max(registry.max_chain, chain)
        registry.complete_swap(1)
        return True, {
            "chain": chain,
            "cleared": total,
            "score": registry.score,
            "moves": registry.moves_left,
        }

    def _has_any_match(self):
        return any(match_mask(self.registry.board))

    def undo(self):
        """Roll back the most recent successful swap."""
        if not self.registry.has_game():
            return False, "NO_GAME"
        if not self.journal.restore(self.registry):
            return False, "EMPTY_HISTORY"
        self.registry.undos += 1
        return True, {
            "moves": self.registry.moves_left,
            "score": self.registry.score,
            "cleared": self.registry.cleared,
        }

    def filter_color(self, color):
        """Validate a filter request and return the colour argument."""
        if not self.registry.has_game():
            return False, "NO_GAME"
        if color < 1 or color > COLOR_COUNT:
            return False, "BAD_ARG"
        return True, color
