import ranking


def collect(state):
    total = len(state["quests"])
    active = 0
    done = 0
    done_reward = 0
    pending_reward = 0
    total_pct = 0
    for quest in state["quests"]:
        pct = quest.percent()
        total_pct += pct
        if quest.progress >= quest.target:
            done += 1
            done_reward += quest.reward
        else:
            active += 1
            pending_reward += quest.reward
    average = 0
    if total > 0:
        average = total_pct // total
    best = ranking.best_quest(state)
    best_id = 0 if best is None else best.qid
    return {
        "total": total, "active": active, "done": done,
        "done_reward": done_reward, "pending_reward": pending_reward,
        "avg_pct": average, "best": best_id,
    }


def format_stats(state):
    data = collect(state)
    return ("S total=%d active=%d done=%d done_reward=%d pending_reward=%d "
            "avg_pct=%d best=%d" % (
                data["total"], data["active"], data["done"],
                data["done_reward"], data["pending_reward"],
                data["avg_pct"], data["best"]))
