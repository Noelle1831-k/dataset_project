"""Predicate filtering, deterministic sorting and leaderboard extraction."""

from domain import status_value


def _matches(quest, criteria):
    if criteria["status"] is not None:
        if quest.status != status_value(criteria["status"]):
            return False
    if quest.reward < criteria["min"] or quest.reward > criteria["max"]:
        return False
    return True


def _primary(quest, sort_key):
    if sort_key == "reward":
        return quest.reward
    if sort_key == "progress":
        return quest.percent_bps()
    return quest.quest_id


def sort_quests(quests, sort_key, direction):
    by_id = sorted(quests, key=lambda quest: quest.quest_id)
    if sort_key == "id":
        return list(reversed(by_id)) if direction == "desc" else by_id
    ordered = sorted(by_id, key=lambda quest: _primary(quest, sort_key),
                     reverse=(direction == "desc"))
    return ordered


def filter_quests(quests, criteria):
    selected = []
    for quest in quests:
        if _matches(quest, criteria):
            selected.append(quest)
    selected = sort_quests(selected, criteria["sort"], criteria["dir"])
    matched = len(selected)
    shown = selected[:criteria["limit"]]
    lines = ["FILTER matched=%d count=%d" % (matched, len(shown))]
    for quest in shown:
        lines.append("Q " + quest.snapshot_row())
    return lines


def build_leaderboard(quests, count):
    ranked = sorted(quests, key=lambda quest: (-quest.reward, quest.quest_id))
    chosen = ranked[:count]
    lines = ["LEADERBOARD count=%d" % len(chosen)]
    for index, quest in enumerate(chosen, 1):
        lines.append("RANK %d id=%s reward=%d percent=%d" %
                     (index, quest.quest_id, quest.reward, quest.percent_bps()))
    return lines
