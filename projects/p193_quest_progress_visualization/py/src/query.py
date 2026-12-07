import store


def progress_bar(percent):
    filled = percent // 10
    if filled < 0:
        filled = 0
    if filled > 10:
        filled = 10
    return "[" + "#" * filled + "." * (10 - filled) + "]"


def format_quest(quest):
    return "Q %d %d/%d %d %d %d %s %s" % (
        quest.qid, quest.progress, quest.target, quest.percent(),
        quest.reward, quest.priority, quest.status(), progress_bar(quest.percent()))


def matches(quest, mode):
    if mode == "all":
        return True
    if mode == "active":
        return quest.progress < quest.target
    if mode == "done":
        return quest.progress >= quest.target
    return False


def select_quests(state, mode):
    chosen = []
    for quest in state["quests"]:
        if matches(quest, mode):
            chosen.append(quest)
    chosen.sort(key=lambda quest: quest.qid)
    return chosen


def render_list(state, mode):
    return [format_quest(quest) for quest in select_quests(state, mode)]


def render_one(state, qid):
    quest = store.get_quest(state, qid)
    if quest is None:
        return "ERR NOT_FOUND"
    return format_quest(quest)
