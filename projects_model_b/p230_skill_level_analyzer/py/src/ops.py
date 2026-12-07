"""Stateful mutation policy and command-level result construction."""

from domain import build_skill
from lexer import check_keys, decode_skill, parse_int, parse_slug

MUTATION_KEYS = {"skill", "attr", "complexity", "progression"}


class OperationEngine:
    """Applies journaled skill mutations with explicit error contracts."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, values):
        """Create a new skill and journal the prior state."""
        decoded = decode_skill(values, require_all=True)
        if decoded is None:
            return ["ERR ARG"]
        skill_id, attr, complexity, progression = decoded
        if self.registry.exists(skill_id):
            return ["ERR EXISTS"]
        skill = build_skill(skill_id, attr, complexity, progression)
        if skill is None:
            return ["ERR ARG"]
        self.journal.record(self.registry, "REGISTER")
        self.registry.add(skill)
        return [f"OK REGISTER {skill_id} score={skill.score()} status={skill.status()}"]

    def update(self, values):
        """Apply a simultaneous partial field update."""
        decoded = decode_skill(values, require_all=False)
        if decoded is None:
            return ["ERR ARG"]
        skill_id, attr, complexity, progression = decoded
        current = self.registry.get(skill_id)
        if current is None:
            return ["ERR NOTFOUND"]
        changed = current.with_changes(attr, complexity, progression)
        if changed.score() < 0:
            return ["ERR ARG"]
        self.journal.record(self.registry, "UPDATE")
        self.registry.put(changed)
        return [f"OK UPDATE {skill_id} score={changed.score()} status={changed.status()}"]

    def remove(self, values):
        """Delete one skill and report the surviving registry size."""
        if not check_keys(values, {"skill"}) or "skill" not in values:
            return ["ERR ARG"]
        skill_id = parse_slug(values["skill"])
        if skill_id is None:
            return ["ERR ARG"]
        if not self.registry.exists(skill_id):
            return ["ERR NOTFOUND"]
        self.journal.record(self.registry, "REMOVE")
        self.registry.remove(skill_id)
        return [f"OK REMOVE {skill_id} remaining={self.registry.count()}"]

    def rollback(self, values):
        """Replay a snapshot `steps` mutations back in time."""
        if not check_keys(values, {"steps"}) or "steps" not in values:
            return ["ERR ARG"]
        steps = parse_int(values["steps"], 1, 100)
        if steps is None:
            return ["ERR ARG"]
        if not self.journal.rollback(self.registry, steps):
            return ["ERR NOHISTORY"]
        return [f"OK ROLLBACK steps={steps} skills={self.registry.count()}"]
