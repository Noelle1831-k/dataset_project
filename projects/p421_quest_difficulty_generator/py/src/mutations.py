from parser import valid_id, parse_range, parse_field, field_range
from ranking import calculate_score, grade_for
from store import Quest


def _create_message(action, quest):
    score = calculate_score(quest.tier, quest.enemy, quest.skill, quest.time)
    return "OK %s %s %d %s" % (action, quest.qid, score, grade_for(score))


def add_quest(store, history, args):
    qid = args[0]
    if not valid_id(qid):
        return None, "ARG"
    tier, error = parse_range(args[1], 1, 5)
    if error is not None:
        return None, error
    enemy, error = parse_range(args[2], 1, 1000)
    if error is not None:
        return None, error
    skill, error = parse_range(args[3], 1, 1000)
    if error is not None:
        return None, error
    time, error = parse_range(args[4], 1, 300)
    if error is not None:
        return None, error
    if store.has(qid):
        return None, "DUPLICATE"
    if store.count() >= store.capacity:
        return None, "CAPACITY"
    quest = Quest(qid, tier, enemy, skill, time)
    history.record("ADD", None, qid)
    store.put(quest)
    return _create_message("ADD", quest), None


def update_quest(store, history, args):
    qid = args[0]
    if not valid_id(qid):
        return None, "ARG"
    field, error = parse_field(args[1])
    if error is not None:
        return None, error
    low, high = field_range(field)
    value, error = parse_range(args[2], low, high)
    if error is not None:
        return None, error
    quest = store.get(qid)
    if quest is None:
        return None, "NOT_FOUND"
    history.record("UPDATE", quest.clone(), qid)
    if field == "tier":
        quest.tier = value
    elif field == "enemy":
        quest.enemy = value
    elif field == "skill":
        quest.skill = value
    else:
        quest.time = value
    return _create_message("UPDATE", quest), None


def delete_quest(store, history, args):
    qid = args[0]
    if not valid_id(qid):
        return None, "ARG"
    quest = store.get(qid)
    if quest is None:
        return None, "NOT_FOUND"
    history.record("DELETE", quest.clone(), qid)
    store.remove(qid)
    return "OK DELETE %s" % qid, None
