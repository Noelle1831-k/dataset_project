import history
import store


def valid_fields(target, reward, priority):
    return (store.TARGET_MIN <= target <= store.TARGET_MAX
            and store.REWARD_MIN <= reward <= store.REWARD_MAX
            and store.PRIORITY_MIN <= priority <= store.PRIORITY_MAX)


def add_quest(state, qid, target, reward, priority):
    if qid <= 0:
        return "ERR RANGE"
    if len(state["quests"]) >= store.MAX_QUESTS:
        return "ERR CAPACITY"
    if store.find_index(state, qid) >= 0:
        return "ERR EXISTS"
    if not valid_fields(target, reward, priority):
        return "ERR RANGE"
    history.record(state)
    state["quests"].append(store.Quest(qid, target, reward, priority))
    return "OK ADD %d" % qid


def update_quest(state, qid, target, reward, priority):
    if not valid_fields(target, reward, priority):
        return "ERR RANGE"
    quest = store.get_quest(state, qid)
    if quest is None:
        return "ERR NOT_FOUND"
    history.record(state)
    quest.target = target
    quest.reward = reward
    quest.priority = priority
    store.clamp_progress(quest)
    return "OK UPDATE %d" % qid


def apply_act(state, qid, amount):
    if amount < 1 or amount > store.ACT_MAX:
        return "ERR RANGE"
    quest = store.get_quest(state, qid)
    if quest is None:
        return "ERR NOT_FOUND"
    if quest.progress >= quest.target:
        return "ERR DONE"
    history.record(state)
    quest.progress += amount
    store.clamp_progress(quest)
    return "OK ACT %d %d %s" % (qid, quest.progress, quest.status())


def remove_quest(state, qid):
    index = store.find_index(state, qid)
    if index < 0:
        return "ERR NOT_FOUND"
    history.record(state)
    del state["quests"][index]
    return "OK REMOVE %d" % qid
