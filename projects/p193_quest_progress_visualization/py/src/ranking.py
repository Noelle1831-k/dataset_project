def rank_key(quest):
    return (-quest.percent(), -quest.priority, quest.qid)


def ordered_quests(state):
    return sorted(state["quests"], key=rank_key)


def best_quest(state):
    if not state["quests"]:
        return None
    return ordered_quests(state)[0]


def top_quests(state, limit):
    ordered = ordered_quests(state)
    if limit > len(ordered):
        limit = len(ordered)
    return ordered[:limit]


def render_rank(state, limit):
    lines = []
    order = top_quests(state, limit)
    for place, quest in enumerate(order, 1):
        lines.append("R %d %d %d %d %s" % (
            place, quest.qid, quest.percent(), quest.priority, quest.status()))
    return lines
