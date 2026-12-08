"""Indexed character/party repository with aggregate counters."""

from domain import MAX_CHARS, MAX_PARTIES, MAX_MEMBERS


class Repository:
    """Holds every active and tombstoned character plus every party."""

    def __init__(self):
        self.chars = []
        self.parties = []

    def count_chars(self):
        total = 0
        for ch in self.chars:
            if ch.active:
                total += 1
        return total

    def count_parties(self):
        total = 0
        for party in self.parties:
            if party.active:
                total += 1
        return total

    def find_char(self, cid):
        for ch in self.chars:
            if ch.active and ch.cid == cid:
                return ch
        return None

    def find_party(self, pid):
        for party in self.parties:
            if party.active and party.pid == pid:
                return party
        return None

    def slot_for(self, cid):
        """Reuse the tombstone slot of a removed character, else append."""
        for idx, ch in enumerate(self.chars):
            if ch.cid == cid:
                return idx
        return -1

    def add_char(self, char):
        idx = self.slot_for(char.cid)
        if idx >= 0:
            self.chars[idx] = char
            return True
        if len(self.chars) >= MAX_CHARS:
            return False
        self.chars.append(char)
        return True

    def drop_char(self, cid):
        """Deactivate a character and detach it from every party."""
        touched = 0
        ch = self.find_char(cid)
        if ch is None:
            return -1
        ch.active = False
        for party in self.parties:
            if not party.active or cid not in party.members:
                continue
            party.members = [m for m in party.members if m != cid]
            touched += 1
            if len(party.members) == 0:
                party.active = False
        return touched

    def add_party(self, party):
        if len(party.members) > MAX_MEMBERS:
            return False
        idx = -1
        for i, existing in enumerate(self.parties):
            if existing.pid == party.pid:
                idx = i
                break
        if idx >= 0:
            self.parties[idx] = party
            return True
        if len(self.parties) >= MAX_PARTIES:
            return False
        self.parties.append(party)
        return True

    def active_parties(self):
        return [p for p in self.parties if p.active]

    def snapshot(self):
        return ([ch.copy() for ch in self.chars], [p.copy() for p in self.parties])

    def restore(self, snap):
        self.chars, self.parties = snap
