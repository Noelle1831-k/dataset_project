"""Entity container for quests plus lookup and lifecycle helpers."""


class Quest:
    """One quest record; deleted records stay for undo replay."""

    def __init__(self, qid, enemy, skills, time_limit):
        self.qid = qid
        self.enemy = enemy
        self.skills = skills
        self.time_limit = time_limit
        self.revision = 0
        self.deleted = False

    def snapshot(self):
        return {
            "enemy": self.enemy,
            "skills": self.skills,
            "time_limit": self.time_limit,
            "revision": self.revision,
        }

    def restore(self, snap):
        self.enemy = snap["enemy"]
        self.skills = snap["skills"]
        self.time_limit = snap["time_limit"]
        self.revision = snap["revision"]
        self.deleted = False


class Store:
    """Dictionary-backed registry preserving insertion order for scans."""

    def __init__(self):
        self.items = {}
        self.total_created = 0

    def reset(self):
        self.items = {}
        self.total_created = 0

    def add(self, quest):
        self.items[quest.qid] = quest
        self.total_created += 1

    def find(self, qid):
        return self.items.get(qid)

    def find_active(self, qid):
        quest = self.items.get(qid)
        if quest is None or quest.deleted:
            return None
        return quest

    def active(self):
        result = []
        for quest in self.items.values():
            if not quest.deleted:
                result.append(quest)
        return result

    def mark_deleted(self, qid, flag):
        quest = self.items.get(qid)
        if quest is None:
            return False
        quest.deleted = flag
        return True

    def drop(self, qid):
        if qid in self.items:
            del self.items[qid]
            return True
        return False

    def size(self):
        return len(self.items)
