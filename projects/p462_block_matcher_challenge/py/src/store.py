"""Board storage, initialization, and small state accessors."""

COLOR_COUNT = 5


class Game:
    def __init__(self, rows, cols, moves, level, seed):
        self.rows = rows
        self.cols = cols
        self.moves = moves
        self.level = level
        self.seed = seed
        self.target = 200 + level * 100
        self.board = [[0 for _ in range(cols)] for _ in range(rows)]
        self.score = 0
        self.total_cleared = 0
        self.max_combo = 0
        self.status = "ACTIVE"
        self.valid_swaps = 0
        self.invalid_swaps = 0
        self.color_counts = [0 for _ in range(COLOR_COUNT)]
        self.fill_id = 0
        self.snapshots = []
        self.cascades = []


def create_game(rows, cols, moves, level, seed):
    game = Game(rows, cols, moves, level, seed)
    state = (seed * 131 + level * 17 + 24601) % 32768
    for r in range(rows):
        for c in range(cols):
            state = (state * 1103 + 12345) % 32768
            color = state % COLOR_COUNT
            attempts = 0
            while attempts < 5:
                horizontal = c >= 2 and game.board[r][c - 1] == color and \
                    game.board[r][c - 2] == color
                vertical = r >= 2 and game.board[r - 1][c] == color and \
                    game.board[r - 2][c] == color
                if not horizontal and not vertical:
                    break
                color = (color + 1) % COLOR_COUNT
                attempts += 1
            game.board[r][c] = color
    return game


def in_bounds(game, r, c):
    return r >= 0 and r < game.rows and c >= 0 and c < game.cols


def get_cell(game, r, c):
    return game.board[r][c]


def set_cell(game, r, c, color):
    game.board[r][c] = color


def is_active(game):
    return game.status == "ACTIVE"


def status_text(game):
    if game.status == "WON":
        return "WON"
    if game.status == "LOST":
        return "LOST"
    return "ACTIVE"
