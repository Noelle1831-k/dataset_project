"""CRUD transitions that record inverse actions for rollback."""

from parser import parse_id, parse_score, validate_text, valid_field
from store import Record


def create_row(store, history, args):
    rid = parse_id(args[0])
    name = validate_text(args[1])
    score = parse_score(args[2])
    city = validate_text(args[3])
    if rid is None:
        return "ERR ID"
    if name is None or city is None:
        return "ERR VALUE"
    if score is None:
        return "ERR SCORE"
    if store.get(rid) is not None:
        return "ERR EXISTS"
    record = Record(rid, name, score, city)
    if not store.insert(record):
        return "ERR CAPACITY"
    history.record("create", record.copy())
    return "OK CREATE " + str(rid)


def update_row(store, history, args):
    rid = parse_id(args[0])
    field = args[1]
    if rid is None:
        return "ERR ID"
    if not valid_field(field):
        return "ERR FIELD"
    current = store.get(rid)
    if current is None:
        return "ERR NOT_FOUND"
    if field == "score":
        value = parse_score(args[2])
        if value is None:
            return "ERR SCORE"
    else:
        value = validate_text(args[2])
        if value is None:
            return "ERR VALUE"
    before = current.copy()
    if field == "score":
        current.score = value
    elif field == "name":
        current.name = value
    else:
        current.city = value
    history.record("update", before)
    return "OK UPDATE " + str(rid)


def delete_row(store, history, args):
    rid = parse_id(args[0])
    if rid is None:
        return "ERR ID"
    current = store.get(rid)
    if current is None:
        return "ERR NOT_FOUND"
    store.remove(rid)
    history.record("delete", current.copy())
    return "OK DELETE " + str(rid)
