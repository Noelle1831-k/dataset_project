"""Indexed quest repository and aggregate counters."""

from domain import DomainError, Quest

class Registry:
    """Dictionary-backed store preserving stable identifier ordering."""

    def __init__(self):
        self._quests = {}
        self.registered = 0
        self.removed = 0

    def count(self):
        return len(self._quests)

    def get(self, qid):
        quest = self._quests.get(qid)
        if quest is None:
            raise DomainError("NOT_FOUND", f"unknown quest {qid}")
        return quest

    def find(self, qid):
        return self._quests.get(qid)

    def add(self, quest):
        if quest.qid in self._quests:
            raise DomainError("DUPLICATE", f"quest {quest.qid} exists")
        self._quests[quest.qid] = quest
        self.registered += 1

    def replace(self, quest):
        if quest.qid not in self._quests:
            raise DomainError("NOT_FOUND", f"unknown quest {quest.qid}")
        self._quests[quest.qid] = quest

    def remove(self, qid):
        quest = self.get(qid)
        del self._quests[qid]
        self.removed += 1
        return quest

    def all(self):
        return sorted(self._quests.values(), key=lambda quest: quest.qid)

    def ids(self):
        return sorted(self._quests)

    def clear(self):
        self._quests.clear()

    def restore(self, values):
        self._quests[values["id"]] = Quest(values)
