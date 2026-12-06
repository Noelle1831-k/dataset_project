"""Core board/player containers and shared state accessors."""

from parser import MAX_CELL, MAX_BOARD


class GameState:
    def __init__(self):
        self.n = 0
        self.cells = []
        self.players = {}
        self.history = []
        self.tick = 0
        self.consumed = 0
        self.ready = False

    def reset(self, n):
        self.n = n
        self.cells = [0] * n
        self.players = {}
        self.history = []
        self.tick = 0
        self.consumed = 0
        self.ready = True


def new_state():
    return GameState()


def is_ready(state):
    return state.ready and state.n > 0


def in_bounds(state, pos):
    if pos < 0 or pos >= state.n:
        return False
    return True


def player_count(state):
    return len(state.players)


def get_player(state, pid):
    if pid in state.players:
        return state.players[pid]
    return None


def add_player(state, pid, pos, res):
    player = {"id": pid, "pos": pos, "res": res, "score": 0}
    state.players[pid] = player
    return player


def remove_player(state, pid):
    if pid in state.players:
        del state.players[pid]
        return True
    return False


def sorted_ids(state):
    return sorted(state.players.keys())


def cell_value(state, pos):
    if not in_bounds(state, pos):
        return 0
    return state.cells[pos]


def set_cell(state, pos, value):
    if not in_bounds(state, pos):
        return False
    if value < 0:
        value = 0
    if value > MAX_CELL:
        value = MAX_CELL
    state.cells[pos] = value
    return True


def collect_cell(state, pos):
    """Take the cell value and empty it, counting positive harvests."""
    if not in_bounds(state, pos):
        return 0
    value = state.cells[pos]
    state.cells[pos] = 0
    if value > 0:
        state.consumed += 1
    return value


def board_capacity_ok(n):
    return 1 <= n <= MAX_BOARD
