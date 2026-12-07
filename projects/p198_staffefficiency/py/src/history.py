from store import Employee

MAX_HISTORY = 16


def snapshot(state):
    employees = []
    for emp in state["employees"]:
        employees.append(emp.clone())
    return {
        "budget": state["budget"],
        "step": state["step"],
        "employees": employees,
    }


def record(state, label):
    if len(state["history"]) >= MAX_HISTORY:
        del state["history"][0]
    state["history"].append({"label": label, "snap": snapshot(state)})


def undo(state):
    if len(state["history"]) == 0:
        return None
    entry = state["history"].pop()
    snap = entry["snap"]
    state["budget"] = snap["budget"]
    state["step"] = snap["step"]
    restored = []
    for emp in snap["employees"]:
        restored.append(emp.clone())
    state["employees"] = restored
    return entry["label"]


def depth(state):
    return len(state["history"])


def clear(state):
    state["history"] = []
