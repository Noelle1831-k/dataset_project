"""State-changing ADD, UPDATE and DELETE operations."""

import history
import parser
import store


def error(code):
    return ["ERR " + code]


def do_add(payload):
    fields = parser.split_fields(payload)
    if len(fields) != 5:
        return error("SYNTAX")
    item_id = fields[0]
    title = fields[1]
    category = fields[2]
    if not parser.valid_id(item_id):
        return error("INVALID_ID")
    if len(title) < 1 or len(title) > 120:
        return error("INVALID_TITLE")
    if not parser.valid_category(category):
        return error("INVALID_CATEGORY")
    minutes = parser.parse_range(fields[3], 1, 600)
    if minutes is None:
        return error("INVALID_MINUTES")
    rating = parser.parse_range(fields[4], 1, 5)
    if rating is None:
        return error("INVALID_RATING")
    if store.size() >= store.MAX_ITEMS:
        return error("LIMIT")
    if store.find_index(item_id) >= 0:
        return error("DUP_ID")
    category = parser.normalize_category(category)
    history.record("ADD", item_id)
    record = {
        "id": item_id,
        "title": title,
        "category": category,
        "minutes": minutes,
        "rating": rating,
    }
    store.insert(record)
    return ["OK ADD " + item_id]


def do_update(payload):
    fields = parser.split_fields(payload)
    if len(fields) != 3:
        return error("SYNTAX")
    item_id = fields[0]
    if not parser.valid_id(item_id):
        return error("INVALID_ID")
    minutes = parser.parse_range(fields[1], 1, 600)
    if minutes is None:
        return error("INVALID_MINUTES")
    rating = parser.parse_range(fields[2], 1, 5)
    if rating is None:
        return error("INVALID_RATING")
    record = store.get(item_id)
    if record is None:
        return error("NOT_FOUND")
    history.record("UPDATE", item_id)
    record["minutes"] = minutes
    record["rating"] = rating
    return ["OK UPDATE " + item_id]


def do_delete(payload):
    fields = parser.split_fields(payload)
    if len(fields) != 1:
        return error("SYNTAX")
    item_id = fields[0]
    if not parser.valid_id(item_id):
        return error("INVALID_ID")
    index = store.find_index(item_id)
    if index < 0:
        return error("NOT_FOUND")
    history.record("DELETE", item_id)
    store.remove_at(index)
    return ["OK DELETE " + item_id]
