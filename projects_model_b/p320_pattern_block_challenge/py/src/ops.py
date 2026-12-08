"""State mutations, policy checks, and rollback orchestration."""
from lexer import LexError, need_enum, need_int, need_text
from domain import KIND_AREA, block_area, footprint, is_fit, level_shape, make_block
from journal import capture, restore

ID_MAX = 99999

def ensure_init(state):
    """Reject stateful commands before INIT."""
    if not state.initialized:
        raise LexError("NO_INIT")

def action_init(state, args):
    """Reset the board and journal for a level."""
    level = need_int(args, "level")
    if level < 1 or level > 18:
        raise LexError("BOUNDS")
    rows, cols = level_shape(level)
    state.level = level
    state.rows = rows
    state.cols = cols
    state.initialized = True
    state.registry.clear()
    state.journal.clear()
    return "OK INIT level=%d rows=%d cols=%d target=%d blocks=0 coverage=0" % (
        level, rows, cols, rows * cols)

def action_place(state, args):
    """Validate, snapshot, and register a new placed block."""
    ensure_init(state)
    block_id = need_int(args, "id")
    kind = need_enum(args, "kind", KIND_AREA)
    rot = need_int(args, "rot")
    row = need_int(args, "row")
    col = need_int(args, "col")
    if block_id < 1 or block_id > ID_MAX or rot < 0 or rot > 3:
        raise LexError("BOUNDS")
    if row < 0 or col < 0 or row > 99 or col > 99:
        raise LexError("BOUNDS")
    if state.registry.has(block_id):
        raise LexError("DUP")
    cells = footprint(kind, rot, row, col)
    if not is_fit(cells, state.rows, state.cols):
        raise LexError("BOUNDS")
    if set(cells) & state.registry.occupied():
        raise LexError("OCCUPIED")
    state.journal.push(capture(state))
    block = make_block(block_id, kind, rot, row, col)
    state.registry.add(block)
    return "OK PLACE id=%d kind=%s rot=%d row=%d col=%d area=%d coverage=%d target=%d" % (
        block_id, kind, rot, row, col, block.area,
        state.registry.coverage(), state.rows * state.cols)

def action_move(state, args):
    """Move a placed block, preserving its rotation unless supplied."""
    ensure_init(state)
    block_id = need_int(args, "id")
    row = need_int(args, "row")
    col = need_int(args, "col")
    block = state.registry.find(block_id)
    if block is None or block.status != "placed":
        raise LexError("NOT_FOUND")
    rot = block.rot if "rot" not in args else need_int(args, "rot")
    if rot < 0 or rot > 3 or row < 0 or col < 0 or row > 99 or col > 99:
        raise LexError("BOUNDS")
    cells = footprint(block.kind, rot, row, col)
    if not is_fit(cells, state.rows, state.cols):
        raise LexError("BOUNDS")
    if set(cells) & state.registry.occupied(block_id):
        raise LexError("OCCUPIED")
    state.journal.push(capture(state))
    block.rot, block.row, block.col = rot, row, col
    return "OK MOVE id=%d kind=%s rot=%d row=%d col=%d coverage=%d target=%d" % (
        block_id, block.kind, rot, row, col,
        state.registry.coverage(), state.rows * state.cols)

def action_remove(state, args):
    """Tombstone an active block while retaining its id."""
    ensure_init(state)
    block_id = need_int(args, "id")
    block = state.registry.find(block_id)
    if block is None or block.status != "placed":
        raise LexError("NOT_FOUND")
    state.journal.push(capture(state))
    block.status = "removed"
    return "OK REMOVE id=%d status=removed coverage=%d target=%d" % (
        block_id, state.registry.coverage(), state.rows * state.cols)
