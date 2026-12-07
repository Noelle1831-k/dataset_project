"""Roster and party containers with cloning support for rollback."""


def make_character(cid, name, cls, power, synergy):
    return {
        "id": cid,
        "name": name,
        "cls": cls,
        "power": power,
        "synergy": synergy,
    }


def clone_character(ch):
    return {
        "id": ch["id"],
        "name": ch["name"],
        "cls": ch["cls"],
        "power": ch["power"],
        "synergy": ch["synergy"],
    }


class Store:
    def __init__(self):
        self.roster = []
        self.party = []

    def reset(self):
        self.roster = []
        self.party = []

    def find(self, cid):
        for index, ch in enumerate(self.roster):
            if ch["id"] == cid:
                return index
        return -1

    def get(self, cid):
        index = self.find(cid)
        if index < 0:
            return None
        return self.roster[index]

    def insert(self, ch):
        self.roster.append(ch)
        return ch

    def remove(self, cid):
        index = self.find(cid)
        if index < 0:
            return False
        self.roster.pop(index)
        if cid in self.party:
            self.party.remove(cid)
        return True

    def party_sorted(self):
        return sorted(self.party)

    def snapshot(self):
        roster = [clone_character(ch) for ch in self.roster]
        return roster, list(self.party)

    def restore(self, snap):
        roster, party = snap
        self.roster = [clone_character(ch) for ch in roster]
        self.party = list(party)
