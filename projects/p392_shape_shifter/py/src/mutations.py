from store import Piece, shape_cells, target_hit_count, validate_placement
from history import record_snapshot


MAX_PIECES = 50


def add_piece(game, pid, kind, size):
    if pid in game.pieces:
        return "ERR DUPLICATE"
    if len(game.pieces) >= MAX_PIECES:
        return "ERR LIMIT"
    record_snapshot(game, "ADD")
    game.pieces[pid] = Piece(pid, kind, size)
    return "OK ADD %d" % pid


def place_piece(game, pid, x, y):
    piece = game.pieces.get(pid)
    if piece is None:
        return "ERR MISSING"
    check = validate_placement(game, piece, x, y, piece.rot)
    if check != "OK":
        return check
    prospective = []
    for dx, dy in shape_cells(piece.kind, piece.size, piece.rot):
        prospective.append((x + dx, y + dy))
    covered = target_hit_count(game, prospective)
    record_snapshot(game, "PLACE")
    piece.placed = True
    piece.x = x
    piece.y = y
    return "OK PLACE %d covered=%d" % (pid, covered)


def rotate_piece(game, pid):
    piece = game.pieces.get(pid)
    if piece is None:
        return "ERR MISSING"
    new_rot = (piece.rot + 1) % 4
    if piece.placed:
        check = validate_placement(game, piece, piece.x, piece.y, new_rot)
        if check != "OK":
            return check
    record_snapshot(game, "ROTATE")
    piece.rot = new_rot
    return "OK ROTATE %d rot=%d" % (pid, new_rot)


def remove_piece(game, pid):
    if pid not in game.pieces:
        return "ERR MISSING"
    record_snapshot(game, "REMOVE")
    del game.pieces[pid]
    return "OK REMOVE %d" % pid


def placed_count(game):
    total = 0
    for piece in game.pieces.values():
        if piece.placed:
            total += 1
    return total
