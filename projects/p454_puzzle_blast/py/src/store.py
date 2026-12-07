"""Pure board-state creation, lookup and complete snapshot restoration."""

MAX_N = 9


def in_bounds(game, row, col):
    return 0 <= row < game["n"] and 0 <= col < game["n"]


def get_cell(game, row, col):
    return game["board"][row][col]


def set_cell(game, row, col, value):
    game["board"][row][col] = value


def placement_run(board, row, col, value):
    """A row-major placement only needs to inspect cells above and left."""
    if col >= 2 and board[row][col - 1] == value and board[row][col - 2] == value:
        return True
    if row >= 2 and board[row - 1][col] == value and board[row - 2][col] == value:
        return True
    return False


def create_game(n, colors, moves, target):
    """Build a deterministic board with no pre-existing three-block run."""
    board = []
    for row in range(n):
        cells = []
        board.append(cells)
        for col in range(n):
            value = (row * 17 + col * 31 + row * col * 7 + 5) % colors
            guard = 0
            while guard < colors and placement_run(board, row, col, value):
                value = (value + 1) % colors
                guard += 1
            cells.append(value)
    game = {
        "initialized": True,
        "n": n,
        "colors": colors,
        "board": board,
        "score": 0,
        "moves": moves,
        "target": target,
        "level": 1,
        "cleared": 0,
        "moves_used": 0,
        "refill_state": 20260101,
        "last_combo": 0,
        "game_over": False,
        "history": [],
    }
    return game


def snapshot(game):
    """Copy mutable scalar state and the board, excluding the undo stack."""
    rows = [list(cells) for cells in game["board"]]
    return {
        "board": rows,
        "score": game["score"],
        "moves": game["moves"],
        "target": game["target"],
        "level": game["level"],
        "cleared": game["cleared"],
        "moves_used": game["moves_used"],
        "refill_state": game["refill_state"],
        "last_combo": game["last_combo"],
        "game_over": game["game_over"],
    }


def restore(game, saved):
    """Restore a snapshot in place while deliberately retaining history."""
    game["board"] = [list(cells) for cells in saved["board"]]
    game["score"] = saved["score"]
    game["moves"] = saved["moves"]
    game["target"] = saved["target"]
    game["level"] = saved["level"]
    game["cleared"] = saved["cleared"]
    game["moves_used"] = saved["moves_used"]
    game["refill_state"] = saved["refill_state"]
    game["last_combo"] = saved["last_combo"]
    game["game_over"] = saved["game_over"]
