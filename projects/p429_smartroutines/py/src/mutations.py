import history
import ranking
import store


def add_exercise(state, values):
    if values["id"] in state["exercises"]:
        return "EXISTS"
    if not history.can_record(state):
        return "HISTORY_FULL"
    item = store.new_exercise(values)
    state["exercises"][item["id"]] = item
    history.record(state, {"kind": "EXADD", "id": item["id"]})
    return None


def update_exercise(state, eid, minutes, intensity, calories):
    item = store.get_exercise(state, eid)
    if item is None:
        return "NOT_FOUND"
    if not history.can_record(state):
        return "HISTORY_FULL"
    old = {"minutes": item["minutes"], "intensity": item["intensity"], "calories": item["calories"]}
    history.record(state, {"kind": "EXUPD", "id": eid, "old": old})
    item["minutes"] = minutes
    item["intensity"] = intensity
    item["calories"] = calories
    return None


def delete_exercise(state, eid):
    item = store.get_exercise(state, eid)
    if item is None:
        return "NOT_FOUND"
    if not history.can_record(state):
        return "HISTORY_FULL"
    history.record(state, {"kind": "EXDEL", "id": eid, "old": store.snapshot_exercise(item)})
    del state["exercises"][eid]
    return None


def set_profile(state, values):
    if not history.can_record(state):
        return "HISTORY_FULL"
    old = store.get_user(state, values["id"])
    saved = store.snapshot_user(old) if old is not None else None
    history.record(state, {"kind": "PROFILE", "id": values["id"], "old": saved})
    if old is None:
        state["users"][values["id"]] = store.new_user(values)
    else:
        old["level"] = values["level"]
        old["goal"] = values["goal"]
        old["max_minutes"] = values["max_minutes"]
        old["equipment"] = values["equipment"]
    return None


def generate_plan(state, uid, plan_id):
    user = store.get_user(state, uid)
    if user is None:
        return "USER_NOT_FOUND", None
    if plan_id in state["plans"]:
        return "DUP_PLAN", None
    items = ranking.build_route(state, user)
    if not items:
        return "NO_MATCH", None
    if not history.can_record(state):
        return "HISTORY_FULL", None
    plan = {"id": plan_id, "user_id": uid, "items": items,
            "minutes": sum(item["minutes"] for item in items),
            "calories": sum(item["calories"] for item in items), "completed": False}
    state["plans"][plan_id] = plan
    history.record(state, {"kind": "GEN", "id": plan_id})
    return None, plan


def log_plan(state, uid, plan_id, actual_minutes):
    user = store.get_user(state, uid)
    if user is None:
        return "USER_NOT_FOUND", None
    plan = store.get_plan(state, plan_id)
    if plan is None:
        return "PLAN_NOT_FOUND", None
    if plan["user_id"] != uid:
        return "PLAN_USER", None
    if plan["completed"]:
        return "PLAN_DONE", None
    earned = plan["calories"] * actual_minutes // plan["minutes"]
    if not history.can_record(state):
        return "HISTORY_FULL", None
    plan["completed"] = True
    user["sessions"] += 1
    user["total_minutes"] += actual_minutes
    user["total_calories"] += earned
    ids = [item["id"] for item in plan["items"]]
    for eid in ids:
        item = store.get_exercise(state, eid)
        if item is not None:
            item["popularity"] += 1
    history.record(state, {"kind": "LOG", "id": plan_id, "plan_id": plan_id,
                           "item_ids": ids, "minutes": actual_minutes,
                           "calories": earned})
    return None, {"earned": earned}
