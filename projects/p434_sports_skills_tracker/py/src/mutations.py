"""Create, log, update and delete transitions with strict validation order."""

import history
from parser import MAX_CATEGORY_LEN, MAX_ID_LEN, MAX_NAME_LEN, is_ident, parse_int
from store import MAX_SKILLS, Skill, progress_of, status_index


def do_add(store, tokens):
    if len(tokens) != 6:
        return "ERR ARGS"
    sid = tokens[1]
    name = tokens[2]
    category = tokens[3]
    if not is_ident(sid, MAX_ID_LEN):
        return "ERR ARGS"
    if not is_ident(name, MAX_NAME_LEN):
        return "ERR ARGS"
    if not is_ident(category, MAX_CATEGORY_LEN):
        return "ERR ARGS"
    difficulty = parse_int(tokens[4])
    target = parse_int(tokens[5])
    if difficulty is None or target is None:
        return "ERR ARGS"
    if difficulty < 1 or difficulty > 10:
        return "ERR RANGE"
    if target < 1 or target > 1000000:
        return "ERR RANGE"
    if store.get(sid) is not None:
        return "ERR DUP_ID"
    if store.count() >= MAX_SKILLS:
        return "ERR FULL"
    skill = Skill(sid, name, category, difficulty, target)
    store.add(skill)
    history.record(store, False, skill.clone())
    return "OK ADD " + sid


def do_log(store, tokens):
    if len(tokens) != 4:
        return "ERR ARGS"
    reps = parse_int(tokens[2])
    points = parse_int(tokens[3])
    if reps is None or points is None:
        return "ERR ARGS"
    if reps < 1 or reps > 1000 or points < 0 or points > 1000:
        return "ERR RANGE"
    skill = store.get(tokens[1])
    if skill is None:
        return "ERR NO_ID"
    history.record(store, True, skill.clone())
    skill.total_reps += reps
    skill.total_points += points
    if points > skill.best:
        skill.best = points
    skill.log_count += 1
    return "OK LOG %s %d" % (skill.sid, progress_of(skill))


def do_set(store, tokens):
    if len(tokens) != 4:
        return "ERR ARGS"
    skill = store.get(tokens[1])
    if skill is None:
        return "ERR NO_ID"
    field = tokens[2]
    raw = tokens[3]
    if field == "difficulty":
        value = parse_int(raw)
        if value is None:
            return "ERR ARGS"
        if value < 1 or value > 10:
            return "ERR RANGE"
        history.record(store, True, skill.clone())
        skill.difficulty = value
    elif field == "target":
        value = parse_int(raw)
        if value is None:
            return "ERR ARGS"
        if value < 1 or value > 1000000:
            return "ERR RANGE"
        history.record(store, True, skill.clone())
        skill.target = value
    elif field == "status":
        idx = status_index(raw)
        if idx < 0:
            return "ERR STATUS"
        history.record(store, True, skill.clone())
        skill.status = idx
    else:
        return "ERR FIELD"
    return "OK SET %s %s %s" % (skill.sid, field, raw)


def do_del(store, tokens):
    if len(tokens) != 2:
        return "ERR ARGS"
    sid = tokens[1]
    if not is_ident(sid, MAX_ID_LEN):
        return "ERR ARGS"
    idx = store.find_index(sid)
    if idx < 0:
        return "ERR NO_ID"
    skill = store.skills[idx]
    history.record(store, True, skill.clone())
    store.remove_at(idx)
    return "OK DEL " + sid
