"""Piece registration and placement state transitions with invariant checks."""

import history
from store import find_piece, in_bounds, is_free, is_target


def register_piece(engine, piece_id, kind, rot, flip, cells):
    if find_piece(engine, piece_id) is not None:
        return "PIECE"
    piece = {
        "id": piece_id,
        "kind": kind,
        "rot": rot,
        "flip": flip,
        "cells": cells,
        "placed": False,
    }
    engine.pieces[piece_id] = piece
    engine.order.append(piece_id)
    return None


def placement_error(engine, cells, anchor_x, anchor_y):
    for dx, dy in cells:
        cx = anchor_x + dx
        cy = anchor_y + dy
        if not in_bounds(engine, cx, cy):
            return "BOUNDS"
        if not is_target(engine, cx, cy):
            return "MISFIT"
    for dx, dy in cells:
        cx = anchor_x + dx
        cy = anchor_y + dy
        if not is_free(engine, cx, cy):
            return "OCCUPIED"
    return None


def place_piece(engine, piece_id, anchor_x, anchor_y):
    piece = find_piece(engine, piece_id)
    if piece is None:
        return ("PLACE", None)
    if piece["placed"]:
        return ("PLACED", None)
    error = placement_error(engine, piece["cells"], anchor_x, anchor_y)
    if error is not None:
        return (error, None)
    covered = []
    for dx, dy in piece["cells"]:
        cx = anchor_x + dx
        cy = anchor_y + dy
        engine.occupied[cy][cx] = piece_id
        covered.append((cx, cy))
    piece["placed"] = True
    history.record_place(engine, piece_id, covered)
    return (None, covered)
