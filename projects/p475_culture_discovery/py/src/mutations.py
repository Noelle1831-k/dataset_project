"""Create, update, and delete transitions with undo recording."""

from parser import FIELDS, is_kind, valid_region, valid_title
from store import (
    copy_entry,
    make_entry,
    store_exists,
    store_full,
    store_get,
    store_insert,
    store_remove,
)
from history import record_action, undo_last


def add_entry(store, history, item_id, title, region, kind,
              quality, popularity, visits):
    if store_exists(store, item_id):
        return "DUPLICATE"
    if store_full(store):
        return "FULL"
    entry = make_entry(item_id, title, region, kind,
                       quality, popularity, visits)
    store_insert(store, entry)
    record_action(history, "ADD", item_id, None)
    return None


def normalize_field(field, value):
    if field == "title":
        if not valid_title(value):
            return ("ERR", "BAD_TITLE")
        return ("OK", value)
    if field == "region":
        if not valid_region(value):
            return ("ERR", "BAD_REGION")
        return ("OK", value)
    if field == "kind":
        if not is_kind(value):
            return ("ERR", "BAD_KIND")
        return ("OK", value)
    if field == "quality":
        value = int(value) if value.isdigit() else None
        if value is None:
            return ("ERR", "BAD_INT")
        if value > 100:
            return ("ERR", "RANGE")
        return ("OK", value)
    if field == "popularity":
        value = int(value) if value.isdigit() else None
        if value is None:
            return ("ERR", "BAD_INT")
        if value > 100:
            return ("ERR", "RANGE")
        return ("OK", value)
    if field == "visits":
        value = int(value) if value.isdigit() else None
        if value is None:
            return ("ERR", "BAD_INT")
        if value > 1000000000:
            return ("ERR", "RANGE")
        return ("OK", value)
    return ("ERR", "BAD_FIELD")


def update_entry(store, history, item_id, field, value):
    entry = store_get(store, item_id)
    if entry is None:
        return "NOT_FOUND"
    if field not in FIELDS:
        return "BAD_FIELD"
    status, normalized = normalize_field(field, value)
    if status == "ERR":
        return normalized
    before = copy_entry(entry)
    entry[field] = normalized
    store["order"] += 1
    record_action(history, "UPDATE", item_id, before)
    return None


def delete_entry(store, history, item_id):
    removed = store_remove(store, item_id)
    if removed is None:
        return "NOT_FOUND"
    record_action(history, "DELETE", item_id, removed)
    return None


def undo_entry(store, history):
    record = undo_last(store, history)
    if record is None:
        return None
    return (record["action"], record["id"])
