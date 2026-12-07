"""Core quest containers, lookups, and derived progress state."""
MAX_QUESTS = 100
MAX_OBJECTIVES = 12


def new_state():
    return {"quests": {}, "count": 0, "history": []}


def reset_state(state):
    state["quests"].clear()
    state["count"] = 0
    state["history"].clear()


def find_quest(state, quest_id):
    return state["quests"].get(quest_id)


def make_quest(quest_id, title, category, difficulty, reward):
    return {
        "id": quest_id,
        "title": title,
        "category": category,
        "difficulty": difficulty,
        "reward": reward,
        "objectives": [],
    }


def add_quest(state, quest):
    state["quests"][quest["id"]] = quest
    state["count"] += 1


def remove_quest(state, quest_id):
    quest = state["quests"].pop(quest_id, None)
    if quest is not None:
        state["count"] -= 1
    return quest


def add_objective(quest, weight, desc):
    objective = {"weight": weight, "desc": desc, "done": False}
    quest["objectives"].append(objective)
    return len(quest["objectives"])


def remove_objective(quest):
    if not quest["objectives"]:
        return None
    return quest["objectives"].pop()


def find_objective(quest, index):
    if index < 1 or index > len(quest["objectives"]):
        return None
    return quest["objectives"][index - 1]


def progress_bp(quest):
    total = 0
    done = 0
    for objective in quest["objectives"]:
        total += objective["weight"]
        if objective["done"]:
            done += objective["weight"]
    if total == 0:
        return 0
    return (done * 10000) // total


def quest_status(quest):
    objectives = quest["objectives"]
    if len(objectives) == 0:
        return "OPEN"
    for objective in objectives:
        if not objective["done"]:
            return "OPEN"
    return "DONE"


def objective_counts(quest):
    total = len(quest["objectives"])
    done = 0
    for objective in quest["objectives"]:
        if objective["done"]:
            done += 1
    return done, total


def all_quests(state):
    return sorted(state["quests"].values(), key=lambda item: item["id"])
