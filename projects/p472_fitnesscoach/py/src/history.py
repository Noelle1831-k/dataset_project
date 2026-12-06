"""Undo stack: records inverse payloads and replays them in LIFO order."""

from store import Exercise


def record_add_ex(eid):
    return {"kind": "EX", "key": eid}


def record_del_ex(exercise):
    return {"kind": "DEL", "key": exercise.eid, "ex": exercise.copy()}


def record_profile(uid, user):
    if user is None:
        return {"kind": "USR", "key": uid, "prev": None}
    prev = {"goal": user.goal, "level": user.level,
            "equip_mask": user.equip_mask, "max_duration": user.max_duration}
    return {"kind": "USR", "key": uid, "prev": prev}


def record_log(uid, eid, minutes, calories):
    return {"kind": "LOG", "key": uid, "ex_id": eid,
            "minutes": minutes, "calories": calories}


def revert(state, entry):
    kind = entry["kind"]
    key = entry["key"]
    if kind == "EX":
        if key in state.exercises:
            del state.exercises[key]
        return "OK UNDO EX " + key
    if kind == "DEL":
        state.exercises[key] = entry["ex"]
        return "OK UNDO DEL " + key
    if kind == "USR":
        user = state.users.get(key)
        if user is None:
            return "OK UNDO USR " + key
        prev = entry["prev"]
        if prev is None:
            del state.users[key]
        else:
            user.goal = prev["goal"]
            user.level = prev["level"]
            user.equip_mask = prev["equip_mask"]
            user.max_duration = prev["max_duration"]
        return "OK UNDO USR " + key
    user = state.users.get(key)
    if user is None or not user.sessions:
        return "OK UNDO LOG " + key
    session = user.sessions.pop()
    user.total_min -= session.minutes
    user.total_cal -= session.calories
    return "OK UNDO LOG " + key


def cmd_undo(state, args):
    if len(args) != 1:
        return ["ERR ARG"]
    if not state.undo:
        return ["ERR EMPTY"]
    entry = state.undo.pop()
    return [revert(state, entry)]
