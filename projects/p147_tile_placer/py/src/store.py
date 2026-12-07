"""Board container, per-player score tables and basic state bookkeeping."""

import parser


class Store:
    """Owns the 7x7 grid, tile owners, per-player tallies and the undo log."""

    def __init__(self):
        self.reset(0)

    def reset(self, n_players):
        size = parser.BOARD_SIZE
        self.n_players = n_players
        self.grid = [["." for _ in range(size)] for _ in range(size)]
        self.owners = [[0 for _ in range(size)] for _ in range(size)]
        self.scores = [0] * (n_players + 1)
        self.counts = [0] * (n_players + 1)
        self.played = 0
        self.undone = 0
        self.history = []

    def in_range(self, r, c):
        size = parser.BOARD_SIZE
        return r >= 0 and r < size and c >= 0 and c < size

    def cell(self, r, c):
        return self.grid[r][c]

    def owner(self, r, c):
        return self.owners[r][c]

    def valid_pid(self, pid):
        return pid is not None and pid >= 1 and pid <= self.n_players

    def set_cell(self, r, c, tile, pid):
        self.grid[r][c] = tile
        self.owners[r][c] = pid

    def clear_cell(self, r, c):
        self.grid[r][c] = "."
        self.owners[r][c] = 0

    def bump(self, pid, delta):
        self.scores[pid] += delta

    def total_tiles(self):
        total = 0
        for pid in range(1, self.n_players + 1):
            total += self.counts[pid]
        return total

    def best_score(self):
        best = 0
        for pid in range(1, self.n_players + 1):
            if self.scores[pid] > best:
                best = self.scores[pid]
        return best

    def score_sum(self):
        total = 0
        for pid in range(1, self.n_players + 1):
            total += self.scores[pid]
        return total

    def cmd_init(self, args):
        """INIT n -> reset the board with n players (1..6)."""
        if len(args) != 1:
            return "ERR BAD_ARGS"
        count = parser.parse_int(args[0])
        if count is None:
            return "ERR BAD_ARGS"
        if count < 1 or count > 6:
            return "ERR BAD_NUM"
        self.reset(count)
        return "OK"

    def cells_of(self, pid):
        cells = []
        for r in range(parser.BOARD_SIZE):
            for c in range(parser.BOARD_SIZE):
                if self.owners[r][c] == pid:
                    cells.append((r, c, self.grid[r][c]))
        return cells
