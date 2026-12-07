"""State container and deterministic board generation."""

STATUS_READY = 0
STATUS_WON = 1
STATUS_OVER = 2


class GameState:
    def __init__(self):
        self.active = False
        self.w = 0
        self.h = 0
        self.colors = 0
        self.seed = 0
        self.moves_left = 0
        self.target = 0
        self.score = 0
        self.cleared = 0
        self.combo = 0
        self.max_combo = 0
        self.status = STATUS_READY
        self.board = []
        self.history = []

    def reset(self, w, h, colors, seed, moves, target):
        self.active = True
        self.w = w
        self.h = h
        self.colors = colors
        self.seed = seed
        self.moves_left = moves
        self.target = target
        self.score = 0
        self.cleared = 0
        self.combo = 0
        self.max_combo = 0
        self.status = STATUS_READY
        self.board = [0] * (w * h)
        self.history = []
        self._fill_initial()

    def index(self, r, c):
        return r * self.w + c

    def in_bounds(self, r, c):
        return 0 <= r < self.h and 0 <= c < self.w

    def get(self, r, c):
        return self.board[self.index(r, c)]

    def put(self, r, c, value):
        self.board[self.index(r, c)] = value

    def next_color(self):
        self.seed = (self.seed * 73 + 41) % 1000003
        return self.seed % self.colors

    def _fill_initial(self):
        for r in range(self.h):
            for c in range(self.w):
                value = self.next_color()
                guard = 0
                while guard < self.colors:
                    left_bad = c >= 2 and self.get(r, c - 1) == value and self.get(r, c - 2) == value
                    up_bad = r >= 2 and self.get(r - 1, c) == value and self.get(r - 2, c) == value
                    if not left_bad and not up_bad:
                        break
                    value = (value + 1) % self.colors
                    guard += 1
                self.put(r, c, value)

    def snapshot(self):
        return {
            "board": list(self.board),
            "seed": self.seed,
            "moves": self.moves_left,
            "score": self.score,
            "cleared": self.cleared,
            "combo": self.combo,
            "max_combo": self.max_combo,
            "status": self.status,
        }

    def restore(self, snap):
        self.board = list(snap["board"])
        self.seed = snap["seed"]
        self.moves_left = snap["moves"]
        self.score = snap["score"]
        self.cleared = snap["cleared"]
        self.combo = snap["combo"]
        self.max_combo = snap["max_combo"]
        self.status = snap["status"]

    def color_counts(self):
        counts = [0] * self.colors
        for value in self.board:
            if 0 <= value < self.colors:
                counts[value] += 1
        return counts
