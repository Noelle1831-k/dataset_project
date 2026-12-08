"""Stateful command handlers: seeding, strikes, upgrades and rollback."""

from lexer import MAX_EID, MAX_LEVEL, MAX_POWER, MAX_STEPS, exactly, parse_int
import domain
from journal import JournalLog
from registry import Registry

MAX_UPGRADE = 9
CLEAR_BOUNTY = 100


class OperationEngine:
    """Owns run state, the enemy registry and the rollback journal."""

    def __init__(self):
        self.state = None
        self.registry = Registry()
        self.journal = JournalLog()

    def _seed_state(self, level, weapon):
        return {
            "level": level,
            "weapon": weapon,
            "score": 0,
            "kills": 0,
            "turn": 0,
            "upgrades": {"atk": 0, "def": 0, "spd": 0},
        }

    def _snapshot(self):
        """Record the pre-mutation world for later replay."""
        self.journal.record(self.state, self.registry.items())

    def handle_init(self, args):
        """Reset the run and seed the deterministic wave."""
        if not exactly(args, ("weapon",), ("level",)):
            return ["ERR BAD_ARG"]
        weapon = args["weapon"]
        if domain.weapon_bonus(weapon) is None:
            return ["ERR BAD_ARG"]
        level = 0
        if "level" in args:
            level = parse_int(args["level"], 0, MAX_LEVEL)
            if level is None:
                return ["ERR BAD_ARG"]
        self.state = self._seed_state(level, weapon)
        wave = [domain.make_enemy(eid, level) for eid in range(1, domain.wave_size(level) + 1)]
        self.registry.reset(wave)
        self.journal.clear()
        line = "INIT level=%d weapon=%s enemies=%d hp_pool=%d"
        return [line % (level, weapon, self.registry.size(), domain.hp_pool(level))]

    def handle_engage(self, args):
        """Resolve one integer strike, awarding damage and kill bounty."""
        if self.state is None:
            return ["ERR NO_RUN"]
        if not exactly(args, ("id", "power")):
            return ["ERR BAD_ARG"]
        eid = parse_int(args["id"], 1, MAX_EID)
        power = parse_int(args["power"], 1, MAX_POWER)
        if eid is None or power is None:
            return ["ERR BAD_ARG"]
        enemy = self.registry.get(eid)
        if enemy is None:
            return ["ERR NOT_FOUND"]
        if not enemy["alive"]:
            return ["ERR ENEMY_DOWN"]
        self._snapshot()
        atk = self.state["upgrades"]["atk"]
        dmg = domain.resolve_damage(power, self.state["weapon"], atk, enemy["def"])
        enemy["hp"] -= dmg
        if enemy["hp"] < 0:
            enemy["hp"] = 0
        enemy["damage"] += dmg
        self.state["score"] += dmg
        self.state["turn"] += 1
        lines = ["HIT id=%d dmg=%d hp=%d score=%d" % (eid, dmg, enemy["hp"], self.state["score"])]
        if enemy["hp"] == 0:
            enemy["alive"] = False
            bonus = domain.kill_bonus(enemy["max_hp"])
            self.state["kills"] += 1
            self.state["score"] += bonus
            lines.append("KILL id=%d bonus=%d kills=%d score=%d"
                         % (eid, bonus, self.state["kills"], self.state["score"]))
            if self.registry.alive_count() == 0:
                self.state["score"] += CLEAR_BOUNTY
                lines.append("WAVE_CLEAR bonus=%d score=%d" % (CLEAR_BOUNTY, self.state["score"]))
        return lines

    def handle_upgrade(self, args):
        """Spend score to raise one stat, enforcing the cost policy."""
        if self.state is None:
            return ["ERR NO_RUN"]
        if not exactly(args, ("stat",)):
            return ["ERR BAD_ARG"]
        stat = args["stat"]
        if not domain.is_stat(stat):
            return ["ERR BAD_ARG"]
        level = self.state["upgrades"][stat]
        if level >= MAX_UPGRADE:
            return ["ERR BAD_ARG"]
        cost = domain.upgrade_cost(level)
        if self.state["score"] < cost:
            return ["ERR LOW_SCORE"]
        self._snapshot()
        self.state["score"] -= cost
        self.state["upgrades"][stat] = level + 1
        self.state["turn"] += 1
        return ["UPGRADE stat=%s level=%d cost=%d score=%d"
                % (stat, level + 1, cost, self.state["score"])]

    def handle_rollback(self, args):
        """Replay a snapshot and discard the newer history."""
        if self.state is None:
            return ["ERR NO_RUN"]
        if not exactly(args, ("steps",)):
            return ["ERR BAD_ARG"]
        steps = parse_int(args["steps"], 1, MAX_STEPS)
        if steps is None:
            return ["ERR BAD_ARG"]
        snapshot = self.journal.rollback(steps)
        if snapshot is None:
            return ["ERR NO_HISTORY"]
        self.state = snapshot["state"]
        self.registry.load(snapshot["items"])
        return ["ROLLBACK steps=%d score=%d kills=%d turn=%d alive=%d"
                % (steps, self.state["score"], self.state["kills"],
                   self.state["turn"], self.registry.alive_count())]
