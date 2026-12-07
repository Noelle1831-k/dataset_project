"""Undo snapshots and the record stream used by ranking."""


def make_snapshot(game):
    board_copy = [row[:] for row in game.board]
    return {
        "board": board_copy,
        "score": game.score,
        "moves": game.moves,
        "total_cleared": game.total_cleared,
        "max_combo": game.max_combo,
        "status": game.status,
        "valid_swaps": game.valid_swaps,
        "invalid_swaps": game.invalid_swaps,
        "color_counts": game.color_counts[:],
        "fill_id": game.fill_id,
        "cascade_len": len(game.cascades),
    }


def push_snapshot(game):
    game.snapshots.append(make_snapshot(game))


def discard_last(game):
    if game.snapshots:
        game.snapshots.pop()


def restore_snapshot(game, snap):
    game.board = [row[:] for row in snap["board"]]
    game.score = snap["score"]
    game.moves = snap["moves"]
    game.total_cleared = snap["total_cleared"]
    game.max_combo = snap["max_combo"]
    game.status = snap["status"]
    game.valid_swaps = snap["valid_swaps"]
    game.invalid_swaps = snap["invalid_swaps"]
    game.color_counts = snap["color_counts"][:]
    game.fill_id = snap["fill_id"]
    game.cascades = game.cascades[:snap["cascade_len"]]


def undo(game):
    if not game.snapshots:
        return False
    snap = game.snapshots.pop()
    restore_snapshot(game, snap)
    return True


def record_cascade(game, move_no, combo, cleared, gain):
    game.cascades.append({
        "move": move_no,
        "combo": combo,
        "cleared": cleared,
        "gain": gain,
    })
