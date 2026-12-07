"""Aggregate inventory and board statistics using exact integer arithmetic."""

from store import board_get, piece_cell_count


def board_covered(state):
    covered = 0
    for value in state.board:
        if value:
            covered += 1
    return covered


def placed_pieces(state):
    return [piece for piece in state.pieces.values() if piece.placed]


def median_cells(pieces):
    if not pieces:
        return 0
    counts = sorted(piece_cell_count(piece) for piece in pieces)
    return counts[(len(counts) - 1) // 2]


def stats_line(state):
    pieces = len(state.pieces)
    placed = placed_pieces(state)
    covered = board_covered(state)
    area = state.width * state.height
    free = area - covered
    fill_bp = covered * 10000 // area
    total_cells = 0
    for piece in placed:
        total_cells += piece_cell_count(piece)
    if placed:
        mean_x100 = total_cells * 100 // len(placed)
    else:
        mean_x100 = 0
    median = median_cells(placed)
    return ("STATS pieces=%d placed=%d covered=%d free=%d fill_bp=%d "
            "mean_cells_x100=%d median_cells=%d") % (
                pieces, len(placed), covered, free, fill_bp, mean_x100, median)


def board_snapshot(state):
    snapshot = []
    for y in range(state.height):
        row = []
        for x in range(state.width):
            row.append("1" if board_get(state, x, y) else "0")
        snapshot.append("".join(row))
    return snapshot
