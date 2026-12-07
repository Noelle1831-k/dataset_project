"""Domain entities, block shapes, status constants and board invariants."""

from dataclasses import dataclass

BOARD_SIZE = 8
POOL = ("A", "B", "C", "D", "E", "F")
SHAPES = {
    "A": ((0, 0), (0, 1), (0, 2), (0, 3)),
    "B": ((0, 0), (0, 1), (1, 0), (1, 1)),
    "C": ((0, 0), (0, 1), (0, 2), (1, 1)),
    "D": ((0, 0), (1, 0), (2, 0), (2, 1)),
    "E": ((0, 0), (0, 1), (1, 1), (1, 2)),
    "F": ((0, 0), (0, 1)),
}
STATUSES = ("active", "complete", "stuck", "abandoned")
ACTIVE, COMPLETE, STUCK, ABANDONED = STATUSES


@dataclass
class Run:
    """One playable board plus its score and deterministic block hand."""

    run_id: int
    level: int
    target: int
    score: int = 0
    lines: int = 0
    moves: int = 0
    combo: int = 0
    status: str = ACTIVE
    hand: list = None
    next_index: int = 0
    board: list = None
    move_scores: list = None


def shape_cells(shape):
    """Return immutable offset tuples for a recognized shape."""
    return SHAPES[shape]


def make_run(run_id, level, target):
    """Build a clean run and seed its three-shape hand deterministically."""
    cursor = (7 * run_id + 3 * level) % len(POOL)
    hand = [POOL[(cursor + i) % len(POOL)] for i in range(3)]
    run = Run(run_id=run_id, level=level, target=target,
              hand=hand, next_index=cursor + 3,
              board=[[0 for _ in range(BOARD_SIZE)] for _ in range(BOARD_SIZE)],
              move_scores=[])
    assert_valid(run)
    return run


def assert_valid(run):
    """Check essential board and counter invariants."""
    if run.level < 1 or run.level > 5:
        raise ValueError("level")
    if len(run.board) != BOARD_SIZE:
        raise ValueError("board")
    if run.score < 0 or run.lines < 0 or run.moves < 0:
        raise ValueError("counter")
    if len(run.hand) != 3:
        raise ValueError("hand")
    return True


def fits(run, shape, row, col):
    """Test bounds and occupancy without changing the board."""
    for dr, dc in shape_cells(shape):
        r, c = row + dr, col + dc
        if r < 0 or r >= BOARD_SIZE or c < 0 or c >= BOARD_SIZE:
            return False
        if run.board[r][c] != 0:
            return False
    return True


def any_placement(run):
    """Return true when at least one hand block has a legal placement."""
    for shape in run.hand:
        for row in range(BOARD_SIZE):
            for col in range(BOARD_SIZE):
                if fits(run, shape, row, col):
                    return True
    return False


def clear_lines(run):
    """Clear completed rows and columns, returning the line count."""
    rows = [r for r in range(BOARD_SIZE) if all(run.board[r][c] for c in range(BOARD_SIZE))]
    cols = [c for c in range(BOARD_SIZE) if all(run.board[r][c] for r in range(BOARD_SIZE))]
    for r in rows:
        for c in range(BOARD_SIZE):
            run.board[r][c] = 0
    for c in cols:
        for r in range(BOARD_SIZE):
            run.board[r][c] = 0
    return len(rows) + len(cols)


def advance_hand(run, slot):
    """Remove a selected slot and append the next pooled shape."""
    run.hand.pop(slot)
    run.hand.append(POOL[run.next_index % len(POOL)])
    run.next_index += 1
    return run.hand
