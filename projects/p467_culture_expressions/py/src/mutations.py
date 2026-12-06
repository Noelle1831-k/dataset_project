"""State transitions for adding, editing, and deleting expressions."""

from parser import field_index, parse_uint, valid_form, valid_id, valid_name, valid_title
from store import Record


def add_record(store, history, args):
    if len(args) != 6:
        return "SYNTAX"
    ident, culture, form, title, duration_raw, rating_raw = args
    if not valid_id(ident):
        return "ID"
    if not valid_name(culture):
        return "CULTURE"
    if not valid_form(form):
        return "FORM"
    if not valid_title(title):
        return "TITLE"
    duration = parse_uint(duration_raw)
    if duration is None or duration < 1 or duration > 600:
        return "DURATION"
    rating = parse_uint(rating_raw)
    if rating is None or rating > 100:
        return "RATING"
    if store.find(ident) is not None:
        return "DUP"
    if store.count() >= 200:
        return "CAPACITY"
    record = Record(ident, culture, form, title, duration, rating)
    if not store.add(record):
        return "CAPACITY"
    history.record("add", None, record.clone())
    return ""


def update_record(store, history, args):
    if len(args) != 3:
        return "SYNTAX", None
    ident, field, value = args
    if not valid_id(ident):
        return "ID", None
    index = field_index(field)
    if index < 0:
        return "FIELD", None
    old = store.find(ident)
    if old is None:
        return "NOT_FOUND", None
    updated = old.clone()
    normalized = value
    if field == "culture":
        if not valid_name(value):
            return "CULTURE", None
        updated.culture = value
    elif field == "form":
        if not valid_form(value):
            return "FORM", None
        updated.form = value
    elif field == "title":
        if not valid_title(value):
            return "TITLE", None
        updated.title = value
    elif field == "duration":
        number = parse_uint(value)
        if number is None or number < 1 or number > 600:
            return "DURATION", None
        updated.duration = number
        normalized = str(number)
    else:
        number = parse_uint(value)
        if number is None or number > 100:
            return "RATING", None
        updated.rating = number
        normalized = str(number)
    if not store.replace(updated):
        return "NOT_FOUND", None
    history.record("update", old.clone(), updated.clone())
    return "", normalized


def remove_record(store, history, args):
    if len(args) != 1:
        return "SYNTAX"
    ident = args[0]
    if not valid_id(ident):
        return "ID"
    old = store.find(ident)
    if old is None:
        return "NOT_FOUND"
    if not store.remove(ident):
        return "NOT_FOUND"
    history.record("remove", old.clone(), None)
    return ""
