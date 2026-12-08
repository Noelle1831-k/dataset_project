"""Append-only strike journal that records snapshots for exact rollback."""

import domain


class StrikeRecord:
    """Immutable snapshot of the state immediately before a strike."""

    def __init__(self, hid, vid, energy_before, hp_before, damage):
        self.hid = hid
        self.vid = vid
        self.energy_before = energy_before
        self.hp_before = hp_before
        self.damage = damage


class JournalLog:
    """Bounded history plus the flat damage series used by analytics."""

    def __init__(self, capacity=domain.JOURNAL_CAP):
        self.capacity = capacity
        self.records = []
        self.damages = []

    def full(self):
        return len(self.records) >= self.capacity

    def size(self):
        return len(self.records)

    def record(self, hid, vid, energy_before, hp_before, damage):
        """Append one accepted strike to the replay log."""
        self.records.append(StrikeRecord(hid, vid, energy_before, hp_before, damage))
        self.damages.append(damage)

    def rollback(self, count, registry):
        """Undo `count` strikes in reverse order; None when history is short."""
        if count <= 0 or count > len(self.records):
            return None
        undone = 0
        while undone < count:
            record = self.records.pop()
            self.damages.pop()
            hero = registry.hero(record.hid)
            if hero is not None:
                hero.energy = record.energy_before
                hero.strikes -= 1
                hero.total_damage -= record.damage
            villain = registry.villain(record.vid)
            if villain is not None:
                villain.hp = record.hp_before
                villain.strikes -= 1
                villain.total_damage -= record.damage
            undone += 1
        return undone
