def make_store():
    return {"exercises": {}, "users": {}, "plans": {}, "history": []}


def get_exercise(store, eid):
    return store["exercises"].get(eid)


def get_user(store, uid):
    return store["users"].get(uid)


def get_plan(store, pid):
    return store["plans"].get(pid)


def new_user(values):
    return {"id": values["id"], "level": values["level"], "goal": values["goal"],
            "max_minutes": values["max_minutes"], "equipment": values["equipment"],
            "sessions": 0, "total_minutes": 0, "total_calories": 0}


def new_exercise(values):
    item = dict(values)
    item["popularity"] = 0
    return item


def plan_items(plan):
    return [dict(item) for item in plan["items"]]


def global_counts(store):
    completed = 0
    minutes = 0
    calories = 0
    for plan in store["plans"].values():
        if plan["completed"]:
            completed += 1
    for user in store["users"].values():
        minutes += user["total_minutes"]
        calories += user["total_calories"]
    return len(store["exercises"]), len(store["users"]), len(store["plans"]), completed, minutes, calories


def snapshot_exercise(item):
    return {"id": item["id"], "name": item["name"], "category": item["category"],
            "minutes": item["minutes"], "intensity": item["intensity"],
            "equipment": item["equipment"], "calories": item["calories"],
            "popularity": item["popularity"]}


def snapshot_user(user):
    return dict(user)
