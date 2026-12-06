"""Bounded undo history with inverse state replay."""

from store import Quest

MAX_HISTORY = 256


class Entry:
    __slots__ = ("action", "quest")

    def __init__(self, action, quest):
        self.action = action
        self.quest = quest.clone()


class UndoStack:
    def __init__(self):
        self.entries = []

    def record(self, action, quest):
        if len(self.entries) >= MAX_HISTORY:
            self.entries.pop(0)
        self.entries.append(Entry(action, quest))

    def empty(self):
        return len(self.entries) == 0

    def revert(self, roster):
        if not self.entries:
            return None
        entry = self.entries.pop()
        if entry.action == "ADD":
            roster.erase(entry.quest.qid)
        else:
            roster.insert(entry.quest.clone())
        return (entry.action, entry.quest.qid)
