"""Stateful battle operations, validation policy and mutation journaling."""
from domain import apply_hit, breach_damage, build_enemy, build_sniper
import lexer


class OperationEngine:
    """Executes mutating commands against a registry with undo support."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def initialize(self, tokens):
        """Reset the simulation after validating both scenario bounds."""
        if len(tokens) != 3:
            return "ERR SYNTAX"
        ok_hp, hp, _ = lexer.parse_int(tokens[1], 1, 9999)
        ok_tick, limit, _ = lexer.parse_int(tokens[2], 1, 500)
        if not ok_hp or not ok_tick:
            return "ERR BAD_ARG"
        self.registry.reset(hp, limit)
        self.journal.reset()
        return f"OK INIT base_hp={hp} max_ticks={limit}"

    def register(self, tokens):
        """Create one sniper after duplicate and profile validation."""
        if not self.registry.inited:
            return "ERR NOT_INIT"
        if len(tokens) != 5:
            return "ERR SYNTAX"
        ok_id, ident, code = lexer.parse_id(tokens[1])
        if not ok_id:
            return f"ERR {code}"
        ok_lane, lane, _ = lexer.parse_int(tokens[2], 1, 5)
        if not ok_lane:
            return "ERR BAD_ARG"
        ok_rifle, rifle, code = lexer.parse_rifle(tokens[3])
        if not ok_rifle:
            return f"ERR {code}"
        ok_skill, skill, _ = lexer.parse_int(tokens[4], 1, 100)
        if not ok_skill:
            return "ERR BAD_ARG"
        if self.registry.has_id(ident):
            return "ERR DUP_ID"
        sniper = build_sniper(ident, lane, rifle, skill)
        self.journal.record(self.registry)
        self.registry.add_sniper(sniper)
        return (f"OK REGISTER id={ident} lane={lane} rifle={rifle} "
                f"ammo={sniper.ammo} damage={sniper.damage}")

    def spawn(self, tokens):
        """Create one enemy at the edge of a requested lane."""
        if not self.registry.inited:
            return "ERR NOT_INIT"
        if len(tokens) != 6:
            return "ERR SYNTAX"
        ok_id, ident, code = lexer.parse_id(tokens[1])
        if not ok_id:
            return f"ERR {code}"
        ok_lane, lane, _ = lexer.parse_int(tokens[2], 1, 5)
        ok_hp, hp, _ = lexer.parse_int(tokens[3], 1, 300)
        ok_speed, speed, _ = lexer.parse_int(tokens[4], 1, 30)
        ok_reward, reward, _ = lexer.parse_int(tokens[5], 1, 500)
        if not (ok_lane and ok_hp and ok_speed and ok_reward):
            return "ERR BAD_ARG"
        if self.registry.has_id(ident):
            return "ERR DUP_ID"
        enemy = build_enemy(ident, lane, hp, speed, reward)
        self.journal.record(self.registry)
        self.registry.add_enemy(enemy)
        return (f"OK SPAWN id={ident} lane={lane} hp={hp} "
                f"speed={speed} reward={reward}")

    def engage(self, tokens):
        """Resolve a deterministic shot, including range and ammo policy."""
        if not self.registry.inited:
            return "ERR NOT_INIT"
        if len(tokens) != 3:
            return "ERR SYNTAX"
        ok_sid, sid, code = lexer.parse_id(tokens[1])
        if not ok_sid:
            return f"ERR {code}"
        ok_eid, eid, code = lexer.parse_id(tokens[2])
        if not ok_eid:
            return f"ERR {code}"
        sniper = self.registry.sniper(sid)
        if sniper is None:
            return "ERR NOT_FOUND"
        enemy = self.registry.enemy(eid)
        if enemy is None:
            return "ERR NOT_FOUND"
        if not enemy.active:
            return "ERR TARGET_DOWN"
        if sniper.lane != enemy.lane:
            return "ERR LANE_MISMATCH"
        if sniper.ammo <= 0:
            return "ERR NO_AMMO"
        if enemy.progress > sniper.range_limit:
            return "ERR OUT_OF_RANGE"
        self.journal.record(self.registry)
        sniper.ammo -= 1
        sniper.shots += 1
        remaining, killed = apply_hit(enemy, sniper.damage)
        if killed:
            sniper.kills += 1
            sniper.score += enemy.reward
            self.registry.eliminated += 1
        return (f"OK ENGAGE sniper={sid} enemy={eid} damage={sniper.damage} "
                f"hp_left={remaining} killed={1 if killed else 0} "
                f"score={sniper.score} ammo={sniper.ammo}")

    def step(self, tokens):
        """Advance every live enemy tick by tick and resolve base breaches."""
        if not self.registry.inited:
            return "ERR NOT_INIT"
        if len(tokens) != 2:
            return "ERR SYNTAX"
        ok_ticks, ticks, _ = lexer.parse_int(tokens[1], 1, 50)
        if not ok_ticks:
            return "ERR BAD_ARG"
        if self.registry.ticks + ticks > self.registry.max_ticks:
            return "ERR TICK_LIMIT"
        self.journal.record(self.registry)
        breaches = 0
        for _ in range(ticks):
            self.registry.ticks += 1
            for enemy in self.registry.enemies.values():
                if not enemy.active:
                    continue
                enemy.progress += enemy.speed
                if enemy.progress < 100:
                    continue
                damage = breach_damage(enemy)
                self.registry.base_hp = max(0, self.registry.base_hp - damage)
                enemy.active = False
                self.registry.breached += 1
                breaches += 1
        active = len(self.registry.active_enemies())
        return (f"OK STEP ticks={self.registry.ticks} breaches={breaches} "
                f"base_hp={self.registry.base_hp} enemies={active}")

    def rollback(self, tokens):
        """Rewind a requested number of reversible transactions."""
        if not self.registry.inited:
            return "ERR NOT_INIT"
        if len(tokens) != 2:
            return "ERR SYNTAX"
        ok_steps, steps, _ = lexer.parse_int(tokens[1], 1, 200)
        if not ok_steps:
            return "ERR BAD_ARG"
        if not self.journal.rollback(self.registry, steps):
            return "ERR ROLLBACK_RANGE"
        return (f"OK ROLLBACK restored={steps} ticks={self.registry.ticks} "
                f"snipers={len(self.registry.snipers)} "
                f"enemies={len(self.registry.active_enemies())}")
