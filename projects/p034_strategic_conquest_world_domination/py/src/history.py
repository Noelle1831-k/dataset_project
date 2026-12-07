"""Bounded snapshot stack supporting complete-state undo."""

from store import clone_game

MAX_HISTORY = 40


def new_history():
    return {"states": []}


def history_clear(history):
    history["states"] = []


def history_push(history, game):
    states = history["states"]
    if len(states) >= MAX_HISTORY:
        states.pop(0)
    states.append(clone_game(game))


def history_undo(history):
    if len(history["states"]) == 0:
        return None
    return history["states"].pop()


def history_discard(history):
    if len(history["states"]) == 0:
        return False
    history["states"].pop()
    return True


def history_size(history):
    return len(history["states"])
