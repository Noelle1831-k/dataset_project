"""Create, edit, and delete transitions with validation and undo capture."""

from parser import parse_int, valid_id, valid_text
from store import Item


def add_item(store, history, args):
    if len(args) != 5:
        return "ERR ARG"
    ident, title, category, year_text, rating_text = args
    if not valid_id(ident) or not valid_text(title, 48) or not valid_text(category, 24):
        return "ERR ARG"
    year = parse_int(year_text)
    rating = parse_int(rating_text)
    if year is None or rating is None:
        return "ERR ARG"
    if year < 0 or year > 2100 or rating < 0 or rating > 100:
        return "ERR RANGE"
    if store.exists(ident):
        return "ERR DUP"
    if store.count() >= store.capacity:
        return "ERR FULL"
    history.record(store, "ADD " + ident)
    store.insert(Item(ident, title, category, year, rating))
    return "OK ADD " + ident


def edit_item(store, history, args):
    if len(args) != 3:
        return "ERR ARG"
    ident, field, value = args
    if not valid_id(ident):
        return "ERR ARG"
    item = store.find(ident)
    if item is None:
        return "ERR MISS"
    if field in ("title", "category", "note"):
        limit = 48 if field != "category" else 24
        if not valid_text(value, limit):
            return "ERR ARG"
        if field == "note" and len(item.notes) >= 16:
            return "ERR LIMIT"
    elif field in ("year", "rating", "bookmark", "highlight"):
        number = parse_int(value)
        if number is None:
            return "ERR ARG"
        if field == "year" and (number < 0 or number > 2100):
            return "ERR RANGE"
        if field == "rating" and (number < 0 or number > 100):
            return "ERR RANGE"
        if field in ("bookmark", "highlight") and number not in (0, 1):
            return "ERR RANGE"
    else:
        return "ERR FIELD"
    history.record(store, "EDIT " + ident + " " + field)
    if field == "title":
        item.title = value
    elif field == "category":
        item.category = value
    elif field == "year":
        item.year = parse_int(value)
    elif field == "rating":
        item.rating = parse_int(value)
    elif field == "bookmark":
        item.bookmark = parse_int(value)
    elif field == "highlight":
        item.highlight = parse_int(value)
    else:
        item.notes.append(value)
    return "OK EDIT " + ident + " " + field


def delete_item(store, history, args):
    if len(args) != 1:
        return "ERR ARG"
    ident = args[0]
    if not valid_id(ident):
        return "ERR ARG"
    if not store.exists(ident):
        return "ERR MISS"
    history.record(store, "DEL " + ident)
    store.remove(ident)
    return "OK DEL " + ident
