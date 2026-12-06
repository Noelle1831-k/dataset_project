MAX_HISTORY = 4096


def can_record(store):
    return len(store["history"]) < MAX_HISTORY


def record(store, action):
    store["history"].append(action)


def undo(store):
    if not store["history"]:
        return None, "EMPTY_HISTORY"
    action = store["history"].pop()
    kind = action["kind"]
    target = action["id"]
    if kind == "EXADD":
        store["exercises"].pop(target, None)
    elif kind == "EXUPD":
        old = action["old"]
        item = store["exercises"].get(target)
        if item is not None:
            item["minutes"] = old["minutes"]
            item["intensity"] = old["intensity"]
            item["calories"] = old["calories"]
    elif kind == "EXDEL":
        store["exercises"][target] = action["old"]
    elif kind == "PROFILE":
        if action["old"] is None:
            store["users"].pop(target, None)
        else:
            store["users"][target] = action["old"]
    elif kind == "GEN":
        store["plans"].pop(target, None)
    elif kind == "LOG":
        plan = store["plans"].get(action["plan_id"])
        user = store["users"].get(target)
        if plan is not None:
            plan["completed"] = False
        if user is not None:
            user["sessions"] -= 1
            user["total_minutes"] -= action["minutes"]
            user["total_calories"] -= action["calories"]
        for eid in action["item_ids"]:
            item = store["exercises"].get(eid)
            if item is not None and item["popularity"] > 0:
                item["popularity"] -= 1
    return kind, target
