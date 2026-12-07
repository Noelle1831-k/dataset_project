"""Inverse-action stack that rolls score and rule transitions back."""

MAX_HISTORY = 1024


def score_action(index, player, turn):
    """Capture the fields changed by one SCORE before applying it."""
    return {
        "kind": "score",
        "index": index,
        "prev_total": player.total,
        "prev_plays": player.plays,
        "prev_best": player.best,
        "prev_last": player.last,
        "prev_turn": turn,
    }


def rule_action(state):
    """Capture the complete previous rule configuration."""
    return {
        "kind": "rule",
        "prev_enabled": state.rule_enabled,
        "prev_threshold": state.threshold,
        "prev_bonus": state.bonus,
        "prev_turn": state.turn,
    }


def push_action(state, action):
    """Append an inverse action, discarding the oldest when capacity is full."""
    if len(state.history) >= MAX_HISTORY:
        state.history.pop(0)
    state.history.append(action)


def undo_actions(state, count):
    """Replay inverse actions in LIFO order and return the number undone."""
    done = 0
    while done < count and state.history:
        action = state.history.pop()
        if action["kind"] == "score":
            player = state.players[action["index"]]
            player.total = action["prev_total"]
            player.plays = action["prev_plays"]
            player.best = action["prev_best"]
            player.last = action["prev_last"]
        else:
            state.rule_enabled = action["prev_enabled"]
            state.threshold = action["prev_threshold"]
            state.bonus = action["prev_bonus"]
        state.turn = action["prev_turn"]
        done += 1
    return done
