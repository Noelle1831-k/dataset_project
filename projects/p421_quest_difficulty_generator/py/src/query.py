from parser import valid_id, parse_tier_spec
from ranking import quest_score, grade_for


def format_quest(quest):
    score = quest_score(quest)
    return "QUEST %s %d %d %d %d %d %s" % (
        quest.qid,
        quest.tier,
        quest.enemy,
        quest.skill,
        quest.time,
        score,
        grade_for(score),
    )


def query_one(store, args):
    qid = args[0]
    if not valid_id(qid):
        return None, "ARG"
    quest = store.get(qid)
    if quest is None:
        return None, "NOT_FOUND"
    return "OK " + format_quest(quest), None


def list_quests(store, args):
    tier, error = parse_tier_spec(args[0])
    if error is not None:
        return None, error
    selected = []
    for quest in store.values():
        if tier == 0 or quest.tier == tier:
            selected.append(quest)
    selected.sort(key=lambda item: item.qid)
    output = ["OK LIST %d" % len(selected)]
    for quest in selected:
        output.append(format_quest(quest))
    return "\n".join(output), None
