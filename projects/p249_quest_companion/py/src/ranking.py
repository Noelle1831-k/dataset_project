"""Deterministic multi-key ranking and top-K selection."""
from store import all_quests, progress_bp, quest_status


def rank_key(quest):
    return (-progress_bp(quest), -quest["reward"], quest["id"])


def ranked_quests(state):
    items = all_quests(state)
    return sorted(items, key=rank_key)


def rank_lines(state, limit):
    items = ranked_quests(state)
    chosen = items[:limit]
    lines = ["RANK %d" % len(chosen)]
    for position, quest in enumerate(chosen, 1):
        lines.append("R %d %d %d %d %s" % (
            position, quest["id"], progress_bp(quest), quest["reward"],
            quest["title"]))
    return lines


def best_open_quest(state):
    for quest in ranked_quests(state):
        if quest_status(quest) == "OPEN":
            return quest
    return None
