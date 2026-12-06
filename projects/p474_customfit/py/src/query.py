"""Filtering and ordered listing of workout sessions."""

import store as storelib


def category_of(store, eid):
    exercise = storelib.find_exercise(store, eid)
    if exercise is None:
        return None
    return exercise["category"]


def list_sessions(store, uid, category):
    chosen = []
    total = 0
    for log in store.logs:
        if log["uid"] != uid:
            continue
        if category != "all" and category_of(store, log["eid"]) != category:
            continue
        chosen.append(dict(log))
        total += log["minutes"]
    chosen.sort(key=lambda item: (-item["day"], item["eid"], item["minutes"]))
    return {"uid": uid, "category": category, "items": chosen, "total": total}


def collect_for_user(store, uid):
    result = []
    for log in store.logs:
        if log["uid"] == uid:
            result.append(dict(log))
    return result
