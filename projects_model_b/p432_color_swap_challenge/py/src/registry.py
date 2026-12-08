"""Indexed game repository: current board plus lifetime counters."""

from domain import Board


class Registry:
    """Single-session repository owned by the command loop."""

    def __init__(self):
        self.board = None
        self.moves_left = 0
        self.move_limit = 0
        self.target = 0
        self.score = 0
        self.cleared = 0
        self.max_chain = 0
        self.active = False
        self.games = 0
        self.attempts = 0
        self.valid = 0
        self.invalid = 0
        self.undos = 0

    def has_game(self):
        return self.board is not None

    def start(self, board, moves, target):
        self.games += 1
        self.board = board.clone()
        self.moves_left = moves
        self.move_limit = moves
        self.target = target
        self.score = 0
        self.cleared = 0
        self.max_chain = 0
        self.active = True

    def update_active(self):
        self.active = self.has_game() and self.moves_left > 0 and self.cleared < self.target
        return self.active

    def complete_swap(self, moves_used):
        self.moves_left = max(0, self.moves_left - moves_used)
        self.update_active()

    def snapshot(self):
        return {
            "board": self.board.clone(),
            "moves_left": self.moves_left,
            "score": self.score,
            "cleared": self.cleared,
            "max_chain": self.max_chain,
            "active": self.active,
        }

    def restore(self, snapshot):
        self.board = snapshot["board"].clone()
        self.moves_left = snapshot["moves_left"]
        self.score = snapshot["score"]
        self.cleared = snapshot["cleared"]
        self.max_chain = snapshot["max_chain"]
        self.update_active()

    def cell_count(self, color):
        if not self.has_game():
            return 0
        return sum(1 for value in self.board.cells if value == color)

    def filled_count(self):
        if not self.has_game():
            return 0
        return sum(1 for value in self.board.cells if value != 0)
