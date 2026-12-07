"""Stateful quest operations, team policy, and progress alerts."""
from domain import State, build_member, build_quest, quest_pct
from journal import JournalLog
from registry import Repository


def result(ok, code=None, lines=None):
    """Build the uniform operation result consumed by the CLI router."""
    return {"ok": ok, "code": code, "lines": lines or []}


class OperationEngine:
    """Own mutable planner state and enforce all command invariants."""

    def __init__(self):
        self.state = State()
        self.repo = Repository(self.state)
        self.journal = JournalLog()
        self.journal.reset(self.state)

    def _commit(self, command, note):
        self.journal.record(self.state, command, note)

    def init_party(self, party, capacity):
        """Initialize the single party for this session."""
        if self.state.initialized:
            return result(False, "DUP_INIT")
        self.state.initialized = True
        self.state.party = party
        self.state.capacity = capacity
        self.state.tick = 0
        self._commit("INIT", "party=%s capacity=%d" % (party, capacity))
        return result(True, lines=["OK INIT party=%s capacity=%d" % (party, capacity)])

    def register_member(self, member_id, name, role):
        """Register a unique member subject to party capacity."""
        if not self.state.initialized:
            return result(False, "NOT_INIT")
        if self.repo.member(member_id) is not None:
            return result(False, "DUP_ID")
        if len(self.state.members) >= self.state.capacity:
            return result(False, "CAPACITY")
        member = build_member(member_id, name, role, self.state.next_slot)
        self.repo.add_member(member)
        self._commit("REGISTER", "member=%s role=%s" % (member_id, role))
        return result(True, lines=["OK REGISTER member=%s name=%s role=%s slot=%d"
                                   % (member_id, name, role, member.slot)])

    def create_quest(self, quest_id, title, difficulty, reward):
        """Create a unique open quest with difficulty-scaled target."""
        if not self.state.initialized:
            return result(False, "NOT_INIT")
        if self.repo.quest(quest_id) is not None:
            return result(False, "DUP_ID")
        quest = build_quest(quest_id, title, difficulty, reward)
        self.repo.add_quest(quest)
        self._commit("QUEST", "quest=%s difficulty=%d" % (quest_id, difficulty))
        return result(True, lines=["OK QUEST quest=%s difficulty=%d required=%d reward=%d"
                                   % (quest_id, difficulty, quest.required, reward)])

    def assign_member(self, quest_id, member_id):
        """Add a member to an unfinished quest, respecting a three-slot team."""
        if not self.state.initialized:
            return result(False, "NOT_INIT")
        quest = self.repo.quest(quest_id)
        if quest is None or self.repo.member(member_id) is None:
            return result(False, "NOT_FOUND")
        if quest.status == "done":
            return result(False, "QUEST_STATE")
        if member_id in quest.team:
            return result(False, "DUP_ASSIGN")
        if len(quest.team) >= 3:
            return result(False, "TEAM_FULL")
        quest.team.append(member_id)
        quest.status = "active"
        self._commit("ASSIGN", "quest=%s member=%s" % (quest_id, member_id))
        return result(True, lines=["OK ASSIGN quest=%s member=%s team=%d state=%s"
                                   % (quest_id, member_id, len(quest.team), quest.status)])

    def advance_quest(self, quest_id, points):
        """Apply role-aware progress and complete the quest at its target."""
        quest = self.repo.quest(quest_id)
        if quest is None:
            return result(False, "NOT_FOUND")
        if quest.status != "active":
            return result(False, "QUEST_STATE")
        team_size = len(quest.team)
        roles = {self.repo.member(mid).role for mid in quest.team}
        effective = points + team_size * 3 + len(roles) * 2
        before = quest_pct(quest)
        quest.progress = min(quest.required, quest.progress + effective)
        after = quest_pct(quest)
        if quest.progress >= quest.required:
            quest.status = "done"
            for mid in quest.team:
                member = self.repo.member(mid)
                member.points += quest.reward
                member.completed += 1
        self.state.tick += 1
        lines = ["OK ADVANCE quest=%s applied=%d progress=%d/%d state=%s tick=%d"
                 % (quest_id, effective, quest.progress, quest.required,
                    quest.status, self.state.tick)]
        for threshold in (25, 50, 75, 100):
            if before < threshold <= after:
                lines.append("ALERT quest=%s threshold=%d" % (quest_id, threshold))
        self._commit("ADVANCE", "quest=%s applied=%d state=%s"
                     % (quest_id, effective, quest.status))
        return result(True, lines=lines)

    def rollback(self, steps):
        """Restore a prior snapshot and rebind all stateful indexes."""
        restored, error, tick = self.journal.rollback(steps)
        if error is not None:
            return result(False, error)
        self.state = restored
        self.repo.bind(restored)
        return result(True, lines=["OK ROLLBACK steps=%d tick=%d" % (steps, tick)])
