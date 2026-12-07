"""Deterministic ordering, top-K ranking and placement hint search."""

from store import (board_get, piece_cells, piece_cell_count, find_piece)


def top_placed(state):
    placed = [piece for piece in state.pieces.values() if piece.placed]
    placed.sort(key=lambda piece: (-piece_cell_count(piece), piece.id))
    return placed


def candidate_key(count, piece, x, y, rot):
    return (-count, piece.id, x, y, rot)


def fits_hint(state, cells):
    for x, y in cells:
        if x < 0 or y < 0 or x >= state.width or y >= state.height:
            return False
        if board_get(state, x, y) != 0:
            return False
    return True


def find_hint(state):
    best = None
    best_key = None
    free_cells = 0
    for value in state.board:
        if value == 0:
            free_cells += 1
    unplaced = [piece for piece in state.pieces.values() if not piece.placed]
    unplaced.sort(key=lambda piece: piece.id)
    for piece in unplaced:
        count = piece_cell_count(piece)
        if count > free_cells:
            continue
        if best is not None:
            if count < -best_key[0]:
                continue
            if count == -best_key[0] and piece.id > best[0].id:
                continue
        for x in range(state.width):
            for y in range(state.height):
                for rot in range(4):
                    cells = piece_cells(piece, x, y, rot)
                    if not fits_hint(state, cells):
                        continue
                    key = candidate_key(count, piece, x, y, rot)
                    if best_key is None or key < best_key:
                        best_key = key
                        best = (piece, x, y, rot, count)
    return best
