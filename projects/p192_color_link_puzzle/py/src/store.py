class Game:
    def __init__(self):
        self.rows = 0
        self.cols = 0
        self.initialized = False
        self.board = []
        self.score = 0
        self.moves = 0
        self.adds = 0
        self.links = 0
        self.history = []

    def reset(self, rows, cols):
        self.rows = rows
        self.cols = cols
        self.initialized = True
        self.board = [[0 for _ in range(cols)] for _ in range(rows)]
        self.score = 0
        self.moves = 0
        self.adds = 0
        self.links = 0
        self.history = []

    def inside(self, row, col):
        return 0 <= row < self.rows and 0 <= col < self.cols

    def get(self, row, col):
        if not self.inside(row, col):
            return None
        return self.board[row][col]

    def set(self, row, col, value):
        if self.inside(row, col):
            self.board[row][col] = value

    def filled(self):
        total = 0
        for row in range(self.rows):
            for col in range(self.cols):
                if self.board[row][col] != 0:
                    total += 1
        return total

    def empty(self):
        return self.rows * self.cols - self.filled()

    def color_counts(self):
        counts = {}
        for row in range(self.rows):
            for col in range(self.cols):
                color = self.board[row][col]
                if color != 0:
                    counts[color] = counts.get(color, 0) + 1
        return counts


def create_game():
    return Game()


def make_snapshot(game):
    return {
        "rows": game.rows,
        "cols": game.cols,
        "initialized": game.initialized,
        "board": [line[:] for line in game.board],
        "score": game.score,
        "moves": game.moves,
        "adds": game.adds,
        "links": game.links,
    }


def restore_snapshot(game, snap):
    game.rows = snap["rows"]
    game.cols = snap["cols"]
    game.initialized = snap["initialized"]
    game.board = [line[:] for line in snap["board"]]
    game.score = snap["score"]
    game.moves = snap["moves"]
    game.adds = snap["adds"]
    game.links = snap["links"]
