"""Board container, deterministic cell costs and snapshot/restore plumbing."""

class Board(object):
    """Mutable board state for the current challenge scenario."""

    def __init__(self):
        self.rows = 0
        self.cols = 0
        self.scenario = 0
        self.cost = []
        self.tok = []
        self.vis = []
        self.pr = 0
        self.pc = 0
        self.energy = 0
        self.turn = 0
        self.score = 0
        self.placed = 0
        self.collected = 0
        self.undos = 0

    def active(self):
        return self.rows > 0 and self.cols > 0

    def cells(self):
        return self.rows * self.cols


def cell_cost(r, c, scenario):
    """Deterministic traversal cost in 1..9 derived from coordinates."""
    seed = r * 7 + c * 11 + scenario * 13
    return (seed % 9) + 1


def start_energy(scenario):
    return 100 + scenario * 10


def init_board(board, scenario, rows, cols):
    """Rebuild every derived structure for a fresh scenario run."""
    board.rows = rows
    board.cols = cols
    board.scenario = scenario
    board.cost = []
    board.tok = []
    board.vis = []
    for r in range(rows):
        cost_row = []
        tok_row = []
        vis_row = []
        for c in range(cols):
            cost_row.append(cell_cost(r, c, scenario))
            tok_row.append(0)
            vis_row.append(0)
        board.cost.append(cost_row)
        board.tok.append(tok_row)
        board.vis.append(vis_row)
    board.pr = 0
    board.pc = 0
    board.energy = start_energy(scenario)
    board.turn = 0
    board.score = 0
    board.placed = 0
    board.collected = 0
    board.undos = 0
    board.vis[0][0] = 1
    return board


def clone_state(board):
    """Deep copy of the mutable state used by the undo stack."""
    return {
        "rows": board.rows,
        "cols": board.cols,
        "scenario": board.scenario,
        "cost": [row[:] for row in board.cost],
        "tok": [row[:] for row in board.tok],
        "vis": [row[:] for row in board.vis],
        "pr": board.pr,
        "pc": board.pc,
        "energy": board.energy,
        "turn": board.turn,
        "score": board.score,
        "placed": board.placed,
        "collected": board.collected,
        "undos": board.undos,
    }


def restore_state(board, snap):
    """Write a snapshot back onto the live board object."""
    board.rows = snap["rows"]
    board.cols = snap["cols"]
    board.scenario = snap["scenario"]
    board.cost = [row[:] for row in snap["cost"]]
    board.tok = [row[:] for row in snap["tok"]]
    board.vis = [row[:] for row in snap["vis"]]
    board.pr = snap["pr"]
    board.pc = snap["pc"]
    board.energy = snap["energy"]
    board.turn = snap["turn"]
    board.score = snap["score"]
    board.placed = snap["placed"]
    board.collected = snap["collected"]
    board.undos = snap["undos"]
    return board


def visited_count(board):
    total = 0
    for r in range(board.rows):
        for c in range(board.cols):
            if board.vis[r][c]:
                total += 1
    return total


def max_cost(board):
    best = 0
    for r in range(board.rows):
        for c in range(board.cols):
            if board.cost[r][c] > best:
                best = board.cost[r][c]
    return best


def total_cost(board):
    total = 0
    for r in range(board.rows):
        total += sum(board.cost[r])
    return total
