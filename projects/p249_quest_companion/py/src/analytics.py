"""Aggregate statistics and integer-only report calculations."""
from store import all_quests, objective_counts, progress_bp, quest_status
from query import category_names


def aggregate(state):
    quests = all_quests(state)
    total = len(quests)
    opened = 0
    finished = 0
    objectives = 0
    done_objectives = 0
    rewards = 0
    progress_sum = 0
    for quest in quests:
        status = quest_status(quest)
        if status == "DONE":
            finished += 1
        else:
            opened += 1
        done, count = objective_counts(quest)
        objectives += count
        done_objectives += done
        rewards += quest["reward"]
        progress_sum += progress_bp(quest)
    average = progress_sum // total if total > 0 else 0
    return {
        "quests": total,
        "open": opened,
        "done": finished,
        "objs": objectives,
        "done_objs": done_objectives,
        "reward_total": rewards,
        "progress_avg": average,
        "categories": len(category_names(state)),
    }


def stats_line(state):
    data = aggregate(state)
    return "STATS quests=%d open=%d done=%d objs=%d done_objs=%d reward_total=%d progress_avg=%d categories=%d" % (
        data["quests"], data["open"], data["done"], data["objs"],
        data["done_objs"], data["reward_total"], data["progress_avg"],
        data["categories"])


def completion_ratio(state):
    data = aggregate(state)
    if data["quests"] == 0:
        return 0
    return (data["done"] * 10000) // data["quests"]
