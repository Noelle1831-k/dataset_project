def calculate_score(tier, enemy, skill, time):
    base = tier * 40
    power = enemy * 3
    craft = skill * 2
    urgency = 300 - time
    return base + power + craft + urgency


def grade_for(score):
    if score < 1000:
        return "Easy"
    if score < 1800:
        return "Normal"
    if score < 2600:
        return "Hard"
    return "Epic"


def quest_score(quest):
    return calculate_score(quest.tier, quest.enemy, quest.skill, quest.time)


def sort_for_ranking(quests):
    ranked = sorted(quests, key=lambda q: (-quest_score(q), q.qid))
    return ranked


def top_k(quests, limit):
    ordered = sort_for_ranking(quests)
    return ordered[:limit]


def rank_lines(quests, limit):
    ordered = top_k(quests, limit)
    lines = ["OK TOP %d" % len(ordered)]
    position = 0
    for quest in ordered:
        position += 1
        score = quest_score(quest)
        lines.append("RANK %d %s %d %s" % (position, quest.qid, score, grade_for(score)))
    return "\n".join(lines)
