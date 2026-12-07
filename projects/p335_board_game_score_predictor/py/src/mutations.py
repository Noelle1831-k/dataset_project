"""State transitions: roster creation and observed score recording."""

from parser import is_game_type, is_strategy
from store import ensure_capacity, find_player, new_player
from ranking import bias_of, predict_score


def valid_profile(skill, form, exp, strategy):
    if skill is None or form is None or exp is None:
        return False
    if not is_strategy(strategy):
        return False
    return 0 <= skill <= 1000 and 0 <= form <= 1000 and 0 <= exp <= 1000


def add_player(store, pid, name, skill, form, exp, strategy):
    if not store["initialized"]:
        return ("ERR", "NO_INIT", None)
    if find_player(store, pid) is not None:
        return ("ERR", "DUP_ID", None)
    if not ensure_capacity(store):
        return ("ERR", "CAPACITY", None)
    if not valid_profile(skill, form, exp, strategy):
        return ("ERR", "BAD_NUM", None)
    player = new_player(pid, name, skill, form, exp, strategy)
    store["players"].append(player)
    return ("OK", None, player)


def record_result(store, pid, gtype, actual):
    if not store["initialized"]:
        return ("ERR", "NO_INIT", None)
    if not is_game_type(gtype):
        return ("ERR", "BAD_TYPE", None)
    if actual is None or actual < 0 or actual > 1000:
        return ("ERR", "BAD_NUM", None)
    player = find_player(store, pid)
    if player is None:
        return ("ERR", "NO_PLAYER", None)
    baseline = predict_score(player, gtype, 1)
    player["residual"] += actual - baseline
    player["games"] += 1
    player["actual_sum"] += actual
    detail = {
        "pid": pid,
        "games": player["games"],
        "bias": bias_of(player),
        "score": predict_score(player, gtype, 1),
    }
    return ("OK", None, detail)


def duplicate_selection(ids):
    seen = []
    for pid in ids:
        if pid in seen:
            return True
        seen.append(pid)
    return False
