"""Indexed repositories and aggregate counters over planner state."""
from domain import ROLES, STATUS_ORDER, quest_pct


class Repository:
    """State-bound lookup facade; rebind after a rollback replaces state."""

    def __init__(self, state):
        self.state = state

    def bind(self, state):
        """Point the repository at a restored state object."""
        self.state = state
        return self

    def member(self, member_id):
        """Return a member or None without raising on a missing identifier."""
        return self.state.members.get(member_id)

    def quest(self, quest_id):
        """Return a quest or None without raising on a missing identifier."""
        return self.state.quests.get(quest_id)

    def add_member(self, member):
        """Insert a pre-built member and advance the slot sequence."""
        self.state.members[member.member_id] = member
        self.state.next_slot = member.slot + 1

    def add_quest(self, quest):
        """Insert a pre-built quest into the indexed repository."""
        self.state.quests[quest.quest_id] = quest

    def role_counts(self):
        """Count members for every canonical role."""
        counts = {role: 0 for role in ROLES}
        for member in self.state.members.values():
            counts[member.role] = counts.get(member.role, 0) + 1
        return counts

    def active_count(self):
        """Count team memberships on currently active quests."""
        total = 0
        for quest in self.state.quests.values():
            if quest.status == "active":
                total += len(quest.team)
        return total

    def member_active(self, member_id):
        """Count active quests joined by one member."""
        total = 0
        for quest in self.state.quests.values():
            if quest.status == "active" and member_id in quest.team:
                total += 1
        return total

    def status_counts(self):
        """Return open, active, and done quest totals."""
        counts = {"open": 0, "active": 0, "done": 0}
        for quest in self.state.quests.values():
            counts[quest.status] = counts.get(quest.status, 0) + 1
        return counts

    def member_rows(self):
        """Produce deterministic member rows for reports."""
        rows = []
        for member in self.state.members.values():
            rows.append({
                "id": member.member_id,
                "name": member.name,
                "role": member.role,
                "slot": member.slot,
                "points": member.points,
                "completed": member.completed,
                "active": self.member_active(member.member_id),
            })
        return rows

    def quest_rows(self):
        """Produce deterministic quest rows for reports."""
        rows = []
        for quest in self.state.quests.values():
            rows.append({
                "id": quest.quest_id,
                "title": quest.title,
                "difficulty": quest.difficulty,
                "reward": quest.reward,
                "required": quest.required,
                "progress": quest.progress,
                "pct": quest_pct(quest),
                "status": quest.status,
                "team": list(quest.team),
                "rank": STATUS_ORDER.get(quest.status, 99),
            })
        return rows
