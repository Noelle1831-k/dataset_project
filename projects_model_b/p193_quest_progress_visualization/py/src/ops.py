"""Stateful quest policy operations and snapshot-backed mutations."""

import copy

from domain import (DomainError, STATUS_ACTIVE, STATUS_COMPLETED,
                    STATUS_READY, build_quest, validate_progress)
from journal import JournalLog
from registry import Repository

MAX_ROLLBACK = 100
MAX_AMOUNT = 1000


class OperationEngine:
    def __init__(self):
        self.registry = Repository()
        self.journal = JournalLog()
        self.xp = 0
        self.revision = 0
        self.journal.reset(self._payload())

    def _payload(self):
        return {"registry": copy.deepcopy(self.registry),
                "xp": self.xp, "rev": self.revision}

    def _commit(self):
        if not self.journal.can_checkpoint():
            raise DomainError("FULL")
        self.revision += 1
        self.journal.checkpoint(self._payload())

    def register(self, quest_id, reward, targets):
        if self.registry.find(quest_id) is not None:
            raise DomainError("DUPLICATE")
        if self.registry.size() >= 64:
            raise DomainError("FULL")
        quest = build_quest(quest_id, reward, targets)
        self.registry.add(quest)
        self._commit()
        return ["OK REGISTER id=%s objectives=%d reward=%d" %
                (quest_id, len(targets), reward)]

    def advance(self, quest_id, objective_no, amount):
        quest = self.registry.find(quest_id)
        if quest is None:
            raise DomainError("NOT_FOUND")
        if objective_no < 1 or objective_no > len(quest.targets):
            raise DomainError("ARG")
        if amount < 1 or amount > MAX_AMOUNT:
            raise DomainError("ARG")
        old_status = quest.status
        index = objective_no - 1
        applied = validate_progress(quest, index, amount)
        quest.progress[index] += applied
        quest.refresh_status()
        self._commit()
        lines = ["OK ADVANCE id=%s obj=%d progress=%d target=%d percent=%d status=%s" %
                 (quest_id, objective_no, quest.progress[index],
                  quest.targets[index], quest.percent_bps(),
                  "READY" if quest.status == STATUS_READY else "ACTIVE")]
        if old_status == STATUS_ACTIVE and quest.status == STATUS_READY:
            lines.append("ALERT READY id=%s" % quest_id)
        return lines

    def complete(self, quest_id):
        quest = self.registry.find(quest_id)
        if quest is None:
            raise DomainError("NOT_FOUND")
        if quest.status != STATUS_READY:
            raise DomainError("STATE")
        quest.status = STATUS_COMPLETED
        self.xp += quest.reward
        self._commit()
        return ["OK COMPLETE id=%s earned=%d total=%d" %
                (quest_id, quest.reward, self.xp)]

    def rollback(self, steps):
        if steps < 1 or steps > MAX_ROLLBACK:
            raise DomainError("ARG")
        if self.revision == 0:
            raise DomainError("EMPTY")
        actual = min(steps, self.revision)
        target = self.revision - actual
        payload = self.journal.restore(target)
        self.registry = payload["registry"]
        self.xp = payload["xp"]
        self.revision = payload["rev"]
        self.journal.truncate(target)
        return ["OK ROLLBACK rev=%d undone=%d" % (self.revision, actual)]
