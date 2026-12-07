"""State-changing commands and inverse-history recording."""

from parser import parse_int
from store import (
    HISTORY_CAP,
    copy_idea,
    create_idea,
    find_idea,
    remove_idea,
    add_link,
    find_link,
)


def remember(store, entry):
    while len(store.history) >= HISTORY_CAP:
        store.history.pop(0)
    store.history.append(entry)


def change_idea(store, idea, field, value):
    if field == "page":
        idea["page"] = parse_int(value, 1, 999)
    elif field == "kind":
        idea["kind"] = value
    elif field == "color":
        idea["color"] = value
    elif field == "label":
        idea["label"] = value
    elif field == "weight":
        idea["weight"] = parse_int(value, 1, 100)
    else:
        return False
    return True


def do_create(store, idea_id, page, kind, color, label, weight):
    result = create_idea(store, idea_id, page, kind, color, label, weight)
    if not result.startswith("OK"):
        return result
    idea = find_idea(store, idea_id)
    remember(store, {"action": "CREATE", "idea": copy_idea(idea)})
    return result


def do_update(store, idea_id, field, value):
    idea = find_idea(store, idea_id)
    if idea is None:
        return "ERR NO_ID"
    old = copy_idea(idea)
    if not change_idea(store, idea, field, value):
        return "ERR FIELD"
    remember(store, {"action": "UPDATE", "old": old})
    return "OK UPDATE %d %s" % (idea_id, field)


def do_delete(store, idea_id):
    idea = find_idea(store, idea_id)
    if idea is None:
        return "ERR NO_ID"
    removed = remove_idea(store, idea_id)
    remember(store, {"action": "DELETE", "idea": copy_idea(removed)})
    return "OK DELETE %d" % idea_id


def do_link(store, left, right, strength):
    if find_idea(store, left) is None or find_idea(store, right) is None:
        return "ERR NO_ID"
    if left == right:
        return "ERR SELF"
    old = find_link(store, left, right)
    ok, _prior = add_link(store, left, right, strength)
    if not ok:
        return "ERR CAP"
    remember(store, {
        "action": "LINK",
        "left": left,
        "right": right,
        "old": old,
        "existed": old is not None,
    })
    return "OK LINK %d %d %d" % (left, right, strength)
