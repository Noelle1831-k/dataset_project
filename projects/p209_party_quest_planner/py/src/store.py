"""World containers, indexing helpers and deep snapshot support."""

MAX_MEMBERS = 64
MAX_QUESTS = 64
MAX_TEAM = 6
MAX_HISTORY = 32

OPEN = "OPEN"
DONE = "DONE"
OVERDUE = "OVERDUE"

ROLES = ("TANK", "HEAL", "DPS", "SCOUT")


class State:
    """One mutable world holding party members and quests."""

    def __init__(self):
        self.reset()

    def reset(self):
        self.tick = 0
        self.alerts = 0
        self.members = {}
        self.quests = {}

    def snapshot(self):
        members = {}
        for mid in self.members:
            members[mid] = dict(self.members[mid])
        quests = {}
        for qid in self.quests:
            quest = dict(self.quests[qid])
            quest["team"] = list(self.quests[qid]["team"])
            quest["done_tick"] = self.quests[qid]["done_tick"]
            quests[qid] = quest
        return {
            "tick": self.tick,
            "alerts": self.alerts,
            "members": members,
            "quests": quests,
        }

    def restore(self, snap):
        self.tick = snap["tick"]
        self.alerts = snap["alerts"]
        self.members = {}
        for mid in snap["members"]:
            self.members[mid] = dict(snap["members"][mid])
        self.quests = {}
        for qid in snap["quests"]:
            quest = dict(snap["quests"][qid])
            quest["team"] = list(snap["quests"][qid]["team"])
            self.quests[qid] = quest


def member_ids(state):
    return sorted(state.members.keys())


def quest_ids(state):
    return sorted(state.quests.keys())


def team_power(state, quest):
    total = 0
    for mid in quest["team"]:
        member = state.members.get(mid)
        if member is not None:
            total += member["power"]
    return total


def role_coverage(state, quest):
    seen = {}
    covered = 0
    for mid in quest["team"]:
        member = state.members.get(mid)
        if member is None:
            continue
        role = member["role"]
        if role not in seen:
            seen[role] = True
            covered += 1
    return covered


def release_team(state, quest):
    for mid in quest["team"]:
        member = state.members.get(mid)
        if member is not None:
            member["quest"] = 0
