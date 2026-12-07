"""Mutation transitions for block inventory and placement state."""

from parser import valid_id, valid_shape, command_error
from store import (MAX_PIECES, Piece, cells_fit, clear_piece, find_piece,
                   mark_piece, piece_cells, piece_cell_count)
import history


def _restore_board(state, piece):
    if piece.placed:
        mark_piece(state, piece)


def handle_add(state, block_id, shape, size):
    if not state.initialized:
        return command_error("STATE")
    if not valid_id(block_id):
        return command_error("ID")
    if not valid_shape(shape):
        return command_error("SHAPE")
    if size is None or size < 1 or size > 5:
        return command_error("RANGE")
    if block_id in state.pieces:
        return command_error("EXISTS")
    if len(state.pieces) >= MAX_PIECES:
        return command_error("CAP")
    piece = Piece(block_id, shape, size)
    history.record_action(state, history.ACTION_ADD, piece)
    state.pieces[block_id] = piece
    return "OK ADD " + block_id


def handle_place(state, block_id, x, y, rot):
    if not state.initialized:
        return command_error("STATE")
    piece = find_piece(state, block_id)
    if piece is None:
        return command_error("NOT_FOUND")
    if rot is None or rot < 0 or rot > 3:
        return command_error("RANGE")
    before = piece.clone()
    old_placed = piece.placed
    old_x, old_y, old_rot = piece.x, piece.y, piece.rot
    if old_placed:
        clear_piece(state, piece)
    cells = piece_cells(piece, x, y, rot)
    inside = True
    for cx, cy in cells:
        if cx < 0 or cy < 0 or cx >= state.width or cy >= state.height:
            inside = False
            break
    if not inside:
        piece.x, piece.y, piece.rot, piece.placed = old_x, old_y, old_rot, old_placed
        _restore_board(state, piece)
        return command_error("BOUNDS")
    if not cells_fit(state, cells):
        piece.x, piece.y, piece.rot, piece.placed = old_x, old_y, old_rot, old_placed
        _restore_board(state, piece)
        return command_error("OVERLAP")
    piece.x, piece.y, piece.rot, piece.placed = x, y, rot, True
    history.record_action(state, history.ACTION_PLACE, before)
    mark_piece(state, piece)
    return "OK PLACE %s %d %d %d %d" % (block_id, x, y, rot, len(cells))


def handle_remove(state, block_id):
    if not state.initialized:
        return command_error("STATE")
    piece = find_piece(state, block_id)
    if piece is None:
        return command_error("NOT_FOUND")
    before = piece.clone()
    clear_piece(state, piece)
    history.record_action(state, history.ACTION_REMOVE, before)
    del state.pieces[block_id]
    return "OK REMOVE " + block_id
