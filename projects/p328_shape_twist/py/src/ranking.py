"""Deterministic anchor scan, fit counting and multi-key top-K ranking."""

from mutations import placement_error


def count_fits(engine, cells):
    fits = 0
    first_x = -1
    first_y = -1
    for y in range(engine.h):
        for x in range(engine.w):
            if placement_error(engine, cells, x, y) is None:
                fits += 1
                if first_x < 0:
                    first_x = x
                    first_y = y
    return (fits, first_x, first_y)


def rank_candidates(engine, limit):
    rows = []
    for piece_id in engine.order:
        piece = engine.pieces[piece_id]
        if piece["placed"]:
            continue
        fits, best_x, best_y = count_fits(engine, piece["cells"])
        rows.append({
            "id": piece_id,
            "kind": piece["kind"],
            "fits": fits,
            "x": best_x,
            "y": best_y,
        })
    rows.sort(key=lambda row: (-row["fits"], row["id"]))
    shown = limit
    if shown > len(rows):
        shown = len(rows)
    return (rows[:shown], len(rows))
