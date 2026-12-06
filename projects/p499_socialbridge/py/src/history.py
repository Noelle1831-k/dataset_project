"""LIFO mutation journal with explicit inverse operations."""

import store as data


class History:
    def __init__(self):
        self.records = []


def record_add_profile(history, ident):
    history.records.append({"kind": "add_profile", "id": ident})


def record_update_profile(history, ident, old):
    history.records.append({"kind": "update_profile", "id": ident, "old": old})


def record_delete_profile(history, profile):
    history.records.append({"kind": "delete_profile", "profile": dict(profile)})


def record_new_request(history, rid):
    history.records.append({"kind": "new_request", "rid": rid})


def record_response(history, rid):
    history.records.append({"kind": "response", "rid": rid})


def record_message(history, seq):
    history.records.append({"kind": "message", "seq": seq})


def apply_inverse(store_obj, record):
    kind = record["kind"]
    if kind == "add_profile":
        data.remove_profile(store_obj, record["id"])
    elif kind == "update_profile":
        profile = data.get_profile(store_obj, record["id"])
        if profile is not None:
            profile.update(record["old"])
    elif kind == "delete_profile":
        old = record["profile"]
        data.add_profile(store_obj, old["id"], old["role"], old["field"],
                         old["score"], old["cap"])
    elif kind == "new_request":
        store_obj.requests.pop(record["rid"], None)
    elif kind == "response":
        req = data.get_request(store_obj, record["rid"])
        if req is not None:
            req["status"] = "pending"
    elif kind == "message":
        data.remove_message(store_obj, record["seq"])


def undo(store_obj, history, amount):
    actual = 0
    while actual < amount and len(history.records) > 0:
        record = history.records.pop()
        apply_inverse(store_obj, record)
        actual += 1
    return actual
