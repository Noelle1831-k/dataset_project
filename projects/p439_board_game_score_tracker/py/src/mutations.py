"""State transitions for session creation, scoring, and rule changes."""

import history
import parser
import store


def init_game(state, game, names):
    """Validate and install a brand-new session."""
    if not parser.valid_name(game, 20):
        return "ARG"
    if len(names) < 2:
        return "ARG"
    if len(names) > 8:
        return "TOO_MANY_PLAYERS"
    seen = set()
    for name in names:
        if not parser.valid_name(name, 16):
            return "ARG"
        if name in seen:
            return "DUPLICATE_PLAYER"
        seen.add(name)
    store.reset_state(state, game, names)
    return None


def score_player(state, name, raw):
    """Apply a raw score and optional threshold bonus to one player."""
    if not state.initialized:
        return "NOT_INITIALIZED"
    index = store.find_player(state, name)
    if index < 0:
        return "UNKNOWN_PLAYER"
    player = state.players[index]
    applied = raw
    if state.rule_enabled and raw >= state.threshold:
        applied = raw + state.bonus
    action = history.score_action(index, player, state.turn)
    history.push_action(state, action)
    player.total += applied
    player.plays += 1
    player.last = applied
    if applied > player.best:
        player.best = applied
    state.turn += 1
    return None


def set_rule(state, threshold, bonus):
    """Enable a threshold bonus, recording the previous configuration."""
    if not state.initialized:
        return "NOT_INITIALIZED"
    history.push_action(state, history.rule_action(state))
    state.rule_enabled = True
    state.threshold = threshold
    state.bonus = bonus
    return None


def clear_rule(state):
    """Disable the rule and reset its visible configuration to zero."""
    if not state.initialized:
        return "NOT_INITIALIZED"
    history.push_action(state, history.rule_action(state))
    state.rule_enabled = False
    state.threshold = 0
    state.bonus = 0
    return None
