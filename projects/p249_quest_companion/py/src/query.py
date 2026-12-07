"""Filtering, range scans, and deterministic quest report formatting."""
from store import all_quests, find_quest, objective_counts, progress_bp, quest_status


def quest_line(quest):
    done, total = objective_counts(quest)
    status = quest_status(quest)
    return "Q %d %s %d %d %d %s %d/%d %s" % (
        quest["id"], quest["category"], quest["difficulty"], quest["reward"],
        progress_bp(quest), status, done, total, quest["title"])


def select_quests(state, mode, category=None):
    items = []
    for quest in all_quests(state):
        status = quest_status(quest)
        if mode == "OPEN" and status != "OPEN":
            continue
        if mode == "DONE" and status != "DONE":
            continue
        if mode == "CAT" and quest["category"] != category:
            continue
        items.append(quest)
    return items


def query_list(state, mode, category=None):
    items = select_quests(state, mode, category)
    lines = ["QUESTS %d" % len(items)]
    for quest in items:
        lines.append(quest_line(quest))
    return lines


def detail_lines(state, quest_id):
    quest = find_quest(state, quest_id)
    if quest is None:
        return None
    done, total = objective_counts(quest)
    lines = ["DETAIL %d %s %s %d %d %d %s %d/%d" % (
        quest["id"], quest["title"], quest["category"], quest["difficulty"],
        quest["reward"], progress_bp(quest), quest_status(quest), done, total)]
    for index, objective in enumerate(quest["objectives"], 1):
        lines.append("O %d %d %d %s" % (
            index, objective["weight"], 1 if objective["done"] else 0,
            objective["desc"]))
    return lines


def category_names(state):
    names = []
    for quest in all_quests(state):
        if quest["category"] not in names:
            names.append(quest["category"])
    return names
