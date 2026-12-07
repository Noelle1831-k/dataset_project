"""Stateful development operations: register, invest, plan and rollback."""

from domain import (
    ATTR_HIGH,
    ATTR_LOW,
    LVL_HIGH,
    LVL_LOW,
    PATHS,
    ROLES,
    SKILL_HIGH,
    SKILL_LOW,
    XP_HIGH,
    XP_LOW,
    Character,
    power_of,
)
from journal import JournalLog
from lexer import Fault, read_enum, read_int, read_word, require_keys
from registry import Registry

REGISTER_KEYS = ("ID", "NAME", "ROLE", "LVL", "XP", "ATTR", "SKILL")
INVEST_KEYS = ("ID", "STAT", "PTS")
PLAN_KEYS = ("ID", "PATH", "STEPS")
ROLLBACK_KEYS = ("ID",)
STATS = ("attr", "skill")


class OperationEngine:
    """Owns the registry + journal pair and applies every policy rule."""

    __slots__ = ("registry", "journal")

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, fields):
        require_keys(fields, REGISTER_KEYS)
        cid = read_word(fields, "ID", 1, 8)
        name = read_word(fields, "NAME", 1, 12)
        role = read_enum(fields, "ROLE", ROLES, "BAD_ROLE")
        lvl = read_int(fields, "LVL", LVL_LOW, LVL_HIGH)
        xp = read_int(fields, "XP", XP_LOW, XP_HIGH, required=False, default=0)
        attr = read_int(fields, "ATTR", ATTR_LOW, ATTR_HIGH)
        skill = read_int(fields, "SKILL", SKILL_LOW, SKILL_HIGH)
        if cid in self.registry.items:
            raise Fault("DUPLICATE")
        hero = Character(cid, name, role, lvl, xp, attr, skill)
        self.registry.add(hero)
        line = (
            f"OK REGISTERED id={cid} name={name} role={role} lvl={lvl} "
            f"power={hero.power()} tier={hero.tier()} pool={hero.pool}"
        )
        return [line]

    def invest(self, fields):
        require_keys(fields, INVEST_KEYS)
        cid = read_word(fields, "ID", 1, 8)
        stat = read_enum(fields, "STAT", STATS, "BAD_STAT")
        pts = read_int(fields, "PTS", 1, 1000)
        hero = self.registry.get(cid)
        if pts > hero.pool:
            raise Fault("NO_POINTS")
        self.journal.record(cid, hero.snapshot())
        if stat == "attr":
            hero.attr += pts
        else:
            hero.skill += pts
        hero.pool -= pts
        self.registry.note_mutation()
        line = (
            f"OK INVEST id={cid} stat={stat} pts={pts} attr={hero.attr} "
            f"skill={hero.skill} power={hero.power()} pool={hero.pool}"
        )
        return [line]

    def plan(self, fields):
        require_keys(fields, PLAN_KEYS)
        cid = read_word(fields, "ID", 1, 8)
        path = read_enum(fields, "PATH", PATHS, "BAD_PATH")
        steps = read_int(fields, "STEPS", 1, 6, required=False, default=3)
        hero = self.registry.get(cid)
        if hero.pool <= 0:
            raise Fault("NO_POINTS")
        attr_pct, _ = PATHS[path]
        base = hero.pool // steps
        extra = hero.pool % steps
        attr_total = 0
        skill_total = 0
        lines = [f"OK PLAN id={cid} path={path} steps={steps} pool={hero.pool}"]
        for index in range(steps):
            budget = base + (1 if index < extra else 0)
            gain_attr = (budget * attr_pct) // 100
            gain_skill = budget - gain_attr
            attr_total += gain_attr
            skill_total += gain_skill
            projected = power_of(
                hero.role,
                hero.attr + attr_total,
                hero.skill + skill_total,
                hero.lvl,
                hero.xp,
            )
            lines.append(
                f"STEP n={index + 1} attr={gain_attr} skill={gain_skill} "
                f"power={projected}"
            )
        lines.append(
            f"END PLAN steps={steps} attr_total={attr_total} "
            f"skill_total={skill_total}"
        )
        return lines

    def rollback(self, fields):
        require_keys(fields, ROLLBACK_KEYS)
        cid = read_word(fields, "ID", 1, 8)
        hero = self.registry.get(cid)
        snapshot = self.journal.replay(cid)
        if snapshot is None:
            raise Fault("EMPTY_JOURNAL")
        hero.restore(snapshot)
        self.registry.note_mutation()
        line = (
            f"OK ROLLBACK id={cid} attr={hero.attr} skill={hero.skill} "
            f"power={hero.power()} pool={hero.pool} depth={self.journal.depth(cid)}"
        )
        return [line]
