MAX_QUESTS = 256
TARGET_MIN = 1
TARGET_MAX = 1000
REWARD_MIN = 0
REWARD_MAX = 10000
PRIORITY_MIN = 1
PRIORITY_MAX = 100
ACT_MAX = 1000


class Quest:
    __slots__ = ("qid", "target", "reward", "priority", "progress")

    def __init__(self, qid, target, reward, priority):
        self.qid = qid
        self.target = target
        self.reward = reward
        self.priority = priority
        self.progress = 0

    def percent(self):
        return self.progress * 100 // self.target

    def status(self):
        return "DONE" if self.progress >= self.target else "ACTIVE"


def new_state():
    return {"quests": []}


def find_index(state, qid):
    for index, quest in enumerate(state["quests"]):
        if quest.qid == qid:
            return index
    return -1


def get_quest(state, qid):
    index = find_index(state, qid)
    if index < 0:
        return None
    return state["quests"][index]


def copy_quest(quest):
    clone = Quest(quest.qid, quest.target, quest.reward, quest.priority)
    clone.progress = quest.progress
    return clone


def copy_quests(quests):
    return [copy_quest(quest) for quest in quests]


def clamp_progress(quest):
    if quest.progress > quest.target:
        quest.progress = quest.target
    if quest.progress < 0:
        quest.progress = 0
