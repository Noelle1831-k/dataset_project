"""Quest creation and objective state transitions with invariant checks."""
from store import MAX_OBJECTIVES, MAX_QUESTS, add_objective, add_quest
from store import find_objective, find_quest, progress_bp, quest_status
from history import record


def create_quest(state, quest_id, title, category, difficulty, reward):
    if find_quest(state, quest_id) is not None:
        return "DUP_ID"
    if state["count"] >= MAX_QUESTS:
        return "CAP"
    quest = {
        "id": quest_id,
        "title": title,
        "category": category,
        "difficulty": difficulty,
        "reward": reward,
        "objectives": [],
    }
    add_quest(state, quest)
    record(state, "QUEST", quest_id)
    return None


def attach_objective(state, quest_id, weight, desc):
    quest = find_quest(state, quest_id)
    if quest is None:
        return "NO_QUEST"
    if len(quest["objectives"]) >= MAX_OBJECTIVES:
        return "CAP"
    add_objective(quest, weight, desc)
    record(state, "OBJ", quest_id)
    return None


def complete_objective(state, quest_id, index):
    quest = find_quest(state, quest_id)
    if quest is None:
        return "NO_QUEST"
    if index < 1 or index > len(quest["objectives"]):
        return "INDEX"
    objective = find_objective(quest, index)
    if objective["done"]:
        return "DONE"
    objective["done"] = True
    record(state, "DO", quest_id, index)
    return None


def mutation_result(state, quest_id):
    quest = find_quest(state, quest_id)
    return progress_bp(quest), quest_status(quest)
