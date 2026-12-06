"""Entity containers, catalog indexing and complete-state snapshots."""

MAX_SKILLS = 200
MAX_RANK = 5


class Skill:
    """One catalog skill together with its current learned rank."""

    def __init__(self, skill_id, name, cost, power, tier, req_level):
        self.skill_id = skill_id
        self.name = name
        self.cost = cost
        self.power = power
        self.tier = tier
        self.req_level = req_level
        self.rank = 0

    def score(self):
        """Contribution before set synergy; zero when the skill is unlearned."""
        if self.rank <= 0:
            return 0
        return self.power * self.rank + (self.tier - 1) * 10 * self.rank

    def clone(self):
        copy = Skill(self.skill_id, self.name, self.cost, self.power,
                     self.tier, self.req_level)
        copy.rank = self.rank
        return copy


class PlannerState:
    """Character resources plus an ordered flat skill catalog."""

    def __init__(self):
        self.level = 1
        self.xp = 0
        self.skill_points = 0
        self.skills = []

    def reset(self, level, xp, skill_points):
        self.level = level
        self.xp = xp
        self.skill_points = skill_points
        self.skills = []

    def find(self, skill_id):
        for skill in self.skills:
            if skill.skill_id == skill_id:
                return skill
        return None

    def learned(self):
        return [skill for skill in self.skills if skill.rank > 0]

    def add(self, skill):
        if len(self.skills) >= MAX_SKILLS:
            return False
        self.skills.append(skill)
        return True

    def clone(self):
        copy = PlannerState()
        copy.level = self.level
        copy.xp = self.xp
        copy.skill_points = self.skill_points
        copy.skills = [skill.clone() for skill in self.skills]
        return copy

    def restore(self, snapshot):
        self.level = snapshot.level
        self.xp = snapshot.xp
        self.skill_points = snapshot.skill_points
        self.skills = [skill.clone() for skill in snapshot.skills]

    def learned_count(self):
        count = 0
        for skill in self.skills:
            if skill.rank > 0:
                count += 1
        return count
