"""Mutation commands: exercise CRUD, profile upsert and session logging."""

from parser import is_word, parse_int, muscle_rank, parse_equip_list, GOALS, MUSCLES, EQUIPS
from store import Exercise, Session, User, find_ex, find_user
from history import record_add_ex, record_del_ex, record_profile, record_log


def cmd_ex(state, args):
    if len(args) != 8:
        return ["ERR ARG"]
    eid, name, muscle, equip = args[1], args[2], args[3], args[4]
    if not is_word(eid) or not is_word(name):
        return ["ERR ARG"]
    if muscle_rank(muscle) >= len(MUSCLES) or equip not in EQUIPS:
        return ["ERR ARG"]
    duration = parse_int(args[5], 1, 240)
    intensity = parse_int(args[6], 1, 5)
    calories = parse_int(args[7], 1, 100)
    if duration is None or intensity is None or calories is None:
        return ["ERR ARG"]
    if find_ex(state, eid) is not None:
        return ["ERR DUP"]
    state.exercises[eid] = Exercise(eid, name, muscle, equip, duration, intensity, calories)
    state.undo.append(record_add_ex(eid))
    return ["OK EX " + eid]


def cmd_usr(state, args):
    if len(args) != 6:
        return ["ERR ARG"]
    uid = args[1]
    if not is_word(uid) or args[2] not in GOALS:
        return ["ERR ARG"]
    level = parse_int(args[3], 1, 3)
    mask = parse_equip_list(args[4])
    if level is None or mask is None:
        return ["ERR ARG"]
    duration = parse_int(args[5], 10, 600)
    if duration is None:
        return ["ERR ARG"]
    user = find_user(state, uid)
    if user is None:
        user = User(uid)
        state.users[uid] = user
        state.undo.append(record_profile(uid, None))
    else:
        state.undo.append(record_profile(uid, user))
    user.goal = args[2]
    user.level = level
    user.equip_mask = mask
    user.max_duration = duration
    return ["OK USR " + uid]


def cmd_log(state, args):
    if len(args) != 4:
        return ["ERR ARG"]
    uid, eid = args[1], args[2]
    user = find_user(state, uid)
    if user is None:
        return ["ERR NOUSER"]
    exercise = find_ex(state, eid)
    if exercise is None:
        return ["ERR NOEX"]
    minutes = parse_int(args[3], 1, exercise.duration)
    if minutes is None:
        return ["ERR RANGE"]
    calories = minutes * exercise.cal
    state.seq += 1
    user.sessions.append(Session(eid, exercise.muscle, minutes, calories))
    user.total_min += minutes
    user.total_cal += calories
    state.undo.append(record_log(uid, eid, minutes, calories))
    return ["OK LOG %s %s %d %d %d" % (uid, eid, minutes, calories, len(user.sessions))]


def cmd_del(state, args):
    if len(args) != 2:
        return ["ERR ARG"]
    eid = args[1]
    exercise = find_ex(state, eid)
    if exercise is None:
        return ["ERR NOEX"]
    del state.exercises[eid]
    state.undo.append(record_del_ex(exercise))
    return ["OK DEL " + eid]
