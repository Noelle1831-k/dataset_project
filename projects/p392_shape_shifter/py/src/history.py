from store import clone_piece_map


class Snapshot:
    def __init__(self, action, pieces):
        self.action = action
        self.pieces = pieces


def record_snapshot(game, action):
    game.undo_stack.append(Snapshot(action, clone_piece_map(game.pieces)))


def history_size(game):
    return len(game.undo_stack)


def last_action(game):
    if not game.undo_stack:
        return "NONE"
    return game.undo_stack[-1].action


def undo_count(game, count):
    if count < 1 or count > len(game.undo_stack):
        return "ERR UNDO_EMPTY"
    for _ in range(count):
        snap = game.undo_stack.pop()
        game.pieces = clone_piece_map(snap.pieces)
    return "OK UNDO"


def clear_history(game):
    game.undo_stack = []
