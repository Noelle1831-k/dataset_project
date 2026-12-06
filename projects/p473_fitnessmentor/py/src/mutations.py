"""State transitions: create, delete, update and session logging."""

from parser import (
    MUSCLES, EQUIPS, GOALS, ID_LIMIT, NAME_LIMIT,
    is_token, parse_int, parse_choice, in_range, parse_equip_list,
)
from store import (
    MAX_EXERCISES, MAX_SESSIONS,
    make_exercise, make_member, find_exercise, find_member, count_references,
)
from history import push_undo


def cmd_add(store, toks):
    """ADD id name muscle equip minutes intensity"""
    if len(toks) != 7:
        return ["ERR BAD_ARGS"]
    ex_id = toks[1]
    name = toks[2]
    if not is_token(ex_id, ID_LIMIT):
        return ["ERR BAD_ID"]
    if not is_token(name, NAME_LIMIT):
        return ["ERR BAD_NAME"]
    minutes = parse_int(toks[5])
    intensity = parse_int(toks[6])
    if minutes is None or intensity is None:
        return ["ERR BAD_NUM"]
    muscle = parse_choice(toks[3], MUSCLES)
    if muscle is None:
        return ["ERR BAD_MUSCLE"]
    equip = parse_choice(toks[4], EQUIPS)
    if equip is None:
        return ["ERR BAD_EQUIP"]
    if not in_range(minutes, 5, 90) or not in_range(intensity, 1, 5):
        return ["ERR RANGE"]
    if find_exercise(store, ex_id) is not None:
        return ["ERR DUP_ID"]
    if len(store.exercises) >= MAX_EXERCISES:
        return ["ERR FULL"]
    record = make_exercise(store, ex_id, name, toks[3], toks[4], minutes, intensity)
    store.exercises[ex_id] = record
    push_undo(store, "ADD", {"exercise": record})
    return ["OK ADD " + ex_id]


def cmd_del(store, toks):
    """DEL id"""
    if len(toks) != 2:
        return ["ERR BAD_ARGS"]
    ex_id = toks[1]
    if not is_token(ex_id, ID_LIMIT):
        return ["ERR BAD_ID"]
    record = find_exercise(store, ex_id)
    if record is None:
        return ["ERR NO_EXERCISE"]
    if count_references(store, ex_id) > 0:
        return ["ERR IN_USE"]
    del store.exercises[ex_id]
    push_undo(store, "DEL", {"exercise": record})
    return ["OK DEL " + ex_id]


def cmd_user(store, toks):
    """USER id name goal level equip[,equip...]"""
    if len(toks) != 6:
        return ["ERR BAD_ARGS"]
    member_id = toks[1]
    name = toks[2]
    if not is_token(member_id, ID_LIMIT):
        return ["ERR BAD_ID"]
    if not is_token(name, NAME_LIMIT):
        return ["ERR BAD_NAME"]
    goal = parse_choice(toks[3], GOALS)
    if goal is None:
        return ["ERR BAD_GOAL"]
    level = parse_int(toks[4])
    if level is None:
        return ["ERR BAD_NUM"]
    if not in_range(level, 1, 5):
        return ["ERR RANGE"]
    mask = parse_equip_list(toks[5], EQUIPS)
    if mask is None:
        return ["ERR BAD_EQUIP"]
    if find_member(store, member_id) is not None:
        return ["ERR DUP_ID"]
    if len(store.members) >= 128:
        return ["ERR FULL"]
    record = make_member(store, member_id, name, toks[3], level, mask)
    store.members[member_id] = record
    push_undo(store, "USER", {"member": record})
    return ["OK USER " + member_id]


def cmd_avail(store, toks):
    """AVAIL id minutes"""
    if len(toks) != 3:
        return ["ERR BAD_ARGS"]
    member_id = toks[1]
    if not is_token(member_id, ID_LIMIT):
        return ["ERR BAD_ID"]
    minutes = parse_int(toks[2])
    if minutes is None:
        return ["ERR BAD_NUM"]
    if not in_range(minutes, 5, 240):
        return ["ERR RANGE"]
    member = find_member(store, member_id)
    if member is None:
        return ["ERR NO_MEMBER"]
    old_budget = member["budget"]
    old_has = member["has_budget"]
    member["budget"] = minutes
    member["has_budget"] = True
    payload = {
        "member": member,
        "old_budget": old_budget,
        "old_has_budget": old_has,
    }
    push_undo(store, "AVAIL", payload)
    return ["OK AVAIL %s %d" % (member_id, minutes)]


def cmd_log(store, toks):
    """LOG member exercise minutes rpe"""
    if len(toks) != 5:
        return ["ERR BAD_ARGS"]
    member_id = toks[1]
    ex_id = toks[2]
    if not is_token(member_id, ID_LIMIT) or not is_token(ex_id, ID_LIMIT):
        return ["ERR BAD_ID"]
    minutes = parse_int(toks[3])
    rpe = parse_int(toks[4])
    if minutes is None or rpe is None:
        return ["ERR BAD_NUM"]
    if not in_range(minutes, 1, 180) or not in_range(rpe, 1, 10):
        return ["ERR RANGE"]
    if find_member(store, member_id) is None:
        return ["ERR NO_MEMBER"]
    if find_exercise(store, ex_id) is None:
        return ["ERR NO_EXERCISE"]
    if len(store.sessions) >= MAX_SESSIONS:
        return ["ERR FULL"]
    session = {
        "member": member_id,
        "exercise": ex_id,
        "minutes": minutes,
        "rpe": rpe,
        "index": len(store.sessions),
    }
    store.sessions.append(session)
    push_undo(store, "LOG", {"session": session})
    return ["OK LOG %s %s" % (member_id, ex_id)]
