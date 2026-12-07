"""Stateful INIT, PLACE and UNDO operations with policy checks."""

from domain import ACTIVE, COMPLETE, STUCK, BOARD_SIZE, advance_hand, any_placement, clear_lines, fits, shape_cells
from lexer import LexError, ensure_keys, parse_int


def _active(registry):
    run = registry.active()
    if run is None:
        raise LexError("NO_ACTIVE")
    return run


def init_game(registry, journal, args):
    """Start a run, abandon a stale active one, and reset rollback state."""
    ensure_keys(args, ("level", "target"))
    level = parse_int(args, "level", required=True, low=1, high=5)
    target = parse_int(args, "target", default=5 + 5 * level, low=1, high=60)
    registry.abandon_active()
    run = registry.create(level, target)
    journal.reset()
    return ["OK run=%d level=%d target=%d hand=%s" %
            (run.run_id, run.level, run.target, ",".join(run.hand))]


def _placement_error(run, shape, row, col):
    for dr, dc in shape_cells(shape):
        r, c = row + dr, col + dc
        if r < 0 or r >= BOARD_SIZE or c < 0 or c >= BOARD_SIZE:
            return "BOUNDS"
    if not fits(run, shape, row, col):
        return "OCCUPIED"
    return None


def place_block(registry, journal, args):
    """Validate and commit one hand block, then clear completed lines."""
    ensure_keys(args, ("slot", "row", "col"))
    slot = parse_int(args, "slot", required=True, low=0, high=2)
    row = parse_int(args, "row", required=True, low=0, high=7)
    col = parse_int(args, "col", required=True, low=0, high=7)
    run = _active(registry)
    if run.status != ACTIVE:
        raise LexError("GAME_OVER")
    shape = run.hand[slot]
    problem = _placement_error(run, shape, row, col)
    if problem is not None:
        raise LexError(problem)
    journal.capture(run)
    offsets = shape_cells(shape)
    for dr, dc in offsets:
        run.board[row + dr][col + dc] = 1
    base = len(offsets) * 2
    cleared = clear_lines(run)
    run.combo = run.combo + 1 if cleared > 0 else 0
    bonus = 5 * cleared * (cleared + 1)
    delta = base + bonus
    run.score += delta
    run.lines += cleared
    run.moves += 1
    run.move_scores.append(delta)
    advance_hand(run, slot)
    if run.lines >= run.target:
        run.status = COMPLETE
    elif not any_placement(run):
        run.status = STUCK
    else:
        run.status = ACTIVE
    return ["OK run=%d move=%d slot=%d shape=%s cells=%d lines=%d score=%d status=%s" %
            (run.run_id, run.moves, slot, shape, len(offsets), cleared,
             run.score, run.status)]


def undo_moves(registry, journal, args):
    """Replay newest checkpoints; completed and stuck runs may resume."""
    ensure_keys(args, ("count",))
    count = parse_int(args, "count", default=1, low=1, high=5)
    run = _active(registry)
    applied = journal.rollback(run, count)
    if applied == 0:
        raise LexError("UNDO_EMPTY")
    return ["OK undo=%d run=%d move=%d score=%d lines=%d status=%s" %
            (applied, run.run_id, run.moves, run.score, run.lines, run.status)]
