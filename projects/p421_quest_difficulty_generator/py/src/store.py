class Quest:
    __slots__ = ("qid", "tier", "enemy", "skill", "time")

    def __init__(self, qid, tier, enemy, skill, time):
        self.qid = qid
        self.tier = tier
        self.enemy = enemy
        self.skill = skill
        self.time = time

    def clone(self):
        return Quest(self.qid, self.tier, self.enemy, self.skill, self.time)


class Store:
    def __init__(self):
        self.capacity = 100
        self.quests = {}

    def reset(self, capacity):
        self.capacity = capacity
        self.quests = {}

    def count(self):
        return len(self.quests)

    def has(self, qid):
        return qid in self.quests

    def get(self, qid):
        return self.quests.get(qid)

    def put(self, quest):
        if quest.qid not in self.quests:
            if len(self.quests) >= self.capacity:
                return False
        self.quests[quest.qid] = quest
        return True

    def remove(self, qid):
        if qid not in self.quests:
            return None
        return self.quests.pop(qid)

    def values(self):
        return list(self.quests.values())

    def ids_sorted(self):
        return sorted(self.quests.keys())
