"""Undo journal: records mutations and replays their inverse transitions."""

MAX_UNDO = 256


def record(stack, kind, payload):
    stack.append({"kind": kind, "payload": payload})
    if len(stack) > MAX_UNDO:
        stack.pop(0)
    return len(stack)


def revert_log(state, record_entry):
    rec = state.drop_last_log()
    if rec is None:
        return False
    user = state.find_user(rec.uid)
    if user is None:
        return True
    user.attempts -= 1
    user.points -= rec.awarded
    user.score_sum -= rec.score
    slot = user.skills[rec.skill]
    slot["attempts"] -= 1
    slot["points"] -= rec.awarded
    slot["score_sum"] -= rec.score
    user.best = state.recompute_best(rec.uid)
    return True


def undo_last(state, stack):
    if len(stack) == 0:
        return None
    entry = stack.pop()
    kind = entry["kind"]
    if kind == "USER":
        state.drop_last_user()
    elif kind == "EXERCISE":
        state.drop_last_exercise()
    elif kind == "LOG":
        revert_log(state, entry["payload"])
    elif kind == "GOAL":
        payload = entry["payload"]
        user = state.find_user(payload["uid"])
        if user is not None:
            user.goal = payload["prev"]
    return kind
