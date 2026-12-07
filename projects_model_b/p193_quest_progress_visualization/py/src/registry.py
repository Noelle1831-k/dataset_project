"""Indexed quest repository and aggregate counters."""

from domain import STATUS_ACTIVE, STATUS_COMPLETED, STATUS_READY

MAX_QUESTS = 64


class Repository:
    def __init__(self):
        self._items = {}
        self._order = []

    def size(self):
        return len(self._order)

    def is_empty(self):
        return len(self._order) == 0

    def add(self, quest):
        if quest.quest_id in self._items:
            raise KeyError("DUPLICATE")
        if self.size() >= MAX_QUESTS:
            raise KeyError("FULL")
        self._items[quest.quest_id] = quest
        self._order.append(quest.quest_id)

    def find(self, quest_id):
        return self._items.get(quest_id)

    def require(self, quest_id):
        quest = self.find(quest_id)
        if quest is None:
            raise KeyError("NOT_FOUND")
        return quest

    def all_quests(self):
        return [self._items[quest_id] for quest_id in self._order]

    def count_status(self, status):
        total = 0
        for quest in self.all_quests():
            if quest.status == status:
                total += 1
        return total

    def status_counts(self):
        counts = {STATUS_ACTIVE: 0, STATUS_READY: 0, STATUS_COMPLETED: 0}
        for quest in self.all_quests():
            counts[quest.status] += 1
        return counts

    def reward_total(self):
        total = 0
        for quest in self.all_quests():
            total += quest.reward
        return total

    def progress_bps_total(self):
        total = 0
        for quest in self.all_quests():
            total += quest.percent_bps()
        return total
