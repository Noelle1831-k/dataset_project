"""Piece table, grid containers and game state initialization."""

PIECES = [
    ("I", [(0, 0), (0, 1), (0, 2), (0, 3)]),
    ("O", [(0, 0), (0, 1), (1, 0), (1, 1)]),
    ("T", [(0, 0), (0, 1), (0, 2), (1, 1)]),
    ("L", [(0, 0), (1, 0), (2, 0), (2, 1)]),
    ("S", [(0, 1), (0, 2), (1, 0), (1, 1)]),
    ("J", [(0, 0), (0, 1), (1, 1), (2, 1)]),
    ("Z", [(0, 0), (0, 1), (1, 1), (1, 2)]),
    ("P", [(0, 0), (0, 1), (1, 0)]),
    ("D", [(0, 0), (0, 1)]),
]

MAX_HISTORY = 1024


class State:
    def __init__(self):
        self.size = 0
        self.grid = []
        self.score = 0
        self.steps = 0
        self.seq_pos = 0
        self.game_id = 0
        self.game_counter = 0
        self.active = False
        self.has_game = False
        self.offset = 0
        self.history = []
        self.leaderboard = []


def new_state():
    return State()


def make_grid(size):
    grid = []
    for _ in range(size):
        row = []
        for _ in range(size):
            row.append(0)
        grid.append(row)
    return grid


def piece_name(index):
    return PIECES[index][0]


def piece_cells(index):
    return PIECES[index][1]


def piece_count():
    return len(PIECES)


def offer_index(state, slot):
    return (state.offset + state.seq_pos + slot) % len(PIECES)


def count_filled(state):
    total = 0
    for row in state.grid:
        for cell in row:
            if cell != 0:
                total += 1
    return total


def begin_game(state, size):
    state.size = size
    state.grid = make_grid(size)
    state.score = 0
    state.steps = 0
    state.seq_pos = 0
    state.history = []
    state.game_counter += 1
    state.game_id = state.game_counter
    state.offset = (state.game_id * 2) % len(PIECES)
    state.active = True
    state.has_game = True
    return state
