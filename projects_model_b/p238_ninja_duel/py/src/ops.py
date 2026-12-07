"""Stateful duel operations, damage policy and threshold alert emission."""
from typing import Dict, List

from domain import (FATIGUE_TICK, MAX_NINJAS, MOVES, STATUS_DEFEATED, STATUS_DUELING,
                    STATUS_READY, STYLES, Ninja, style_beats, valid_ninja)
from journal import JournalLog
from lexer import LexError, decode_choice, decode_id, decode_int, require_pairs
from registry import Registry

HEAVY_HIT = 150
LOW_HP_PCT = 20


def compute_damage(actor: Ninja, target: Ninja, move: str, tick: int) -> int:
    """Resolve one attack with ring advantage, guard and fatigue modifiers."""
    defended = target.dfn // 2 if move == "shuriken" else target.dfn
    raw = actor.atk * 100 // (100 + defended)
    if style_beats(actor.style, target.style):
        raw = raw * 125 // 100
    if target.guard == 1 and move != "feint":
        raw = raw * 70 // 100
    if tick >= FATIGUE_TICK:
        raw = raw * 110 // 100
    factor = 100 if move == "strike" else (90 if move == "shuriken" else 50)
    dmg = raw * factor // 100
    return dmg if dmg >= 1 else 1


class OperationEngine:
    """Owns the registry and journal; every command mutates through here."""

    def __init__(self) -> None:
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, tokens: Dict[str, str]) -> List[str]:
        allowed = ("id", "hp", "atk", "def", "spd", "style")
        require_pairs(tokens, allowed, allowed)
        ident = decode_id(tokens["id"])
        hp = decode_int(tokens["hp"], 1, 9999)
        atk = decode_int(tokens["atk"], 1, 999)
        dfn = decode_int(tokens["def"], 0, 999)
        spd = decode_int(tokens["spd"], 0, 999)
        style = decode_choice(tokens["style"], STYLES)
        if self.registry.get(ident) is not None:
            raise LexError("DUPLICATE")
        if len(self.registry.ninjas) >= MAX_NINJAS:
            raise LexError("LIMIT")
        self.journal.push("REGISTER", self.registry.clone())
        ninja = Ninja(ident, hp, atk, dfn, spd, style)
        if not valid_ninja(ninja):
            raise LexError("ARG")
        self.registry.add(ninja)
        return ["OK REGISTER id=%s hp=%d atk=%d def=%d spd=%d style=%s" %
                (ident, hp, atk, dfn, spd, style)]

    def duel(self, tokens: Dict[str, str]) -> List[str]:
        require_pairs(tokens, ("a", "b"), ("a", "b"))
        left = self.registry.get(decode_id(tokens["a"]))
        right = self.registry.get(decode_id(tokens["b"]))
        if left is None or right is None:
            raise LexError("NOT_FOUND")
        if left.id == right.id:
            raise LexError("ARG")
        if left.status != STATUS_READY or right.status != STATUS_READY:
            raise LexError("STATE")
        self.journal.push("DUEL", self.registry.clone())
        left.status = STATUS_DUELING
        right.status = STATUS_DUELING
        left.guard = right.guard = 0
        self.registry.duels.append({"a": left.id, "b": right.id, "tick": 0})
        return ["OK DUEL a=%s b=%s tick=0" % (left.id, right.id)]

    def act(self, tokens: Dict[str, str]) -> List[str]:
        require_pairs(tokens, ("id", "move"), ("id", "move"))
        actor = self.registry.get(decode_id(tokens["id"]))
        if actor is None:
            raise LexError("NOT_FOUND")
        move = decode_choice(tokens["move"], MOVES)
        if actor.status != STATUS_DUELING:
            raise LexError("STATE")
        duel = self.registry.find_duel(actor.id)
        if duel is None:
            raise LexError("STATE")
        if move == "shuriken" and actor.style != "shuriken":
            raise LexError("MOVE")
        target = self.registry.get(duel["b"] if duel["a"] == actor.id else duel["a"])
        if target is None:
            raise LexError("STATE")
        self.journal.push("ACT", self.registry.clone())
        duel["tick"] += 1
        tick = duel["tick"]
        lines: List[str] = []
        if move == "guard":
            actor.guard = 1
            lines.append("OK ACT id=%s move=guard tick=%d target=%s" % (actor.id, tick, target.id))
            return lines
        dmg = compute_damage(actor, target, move, tick)
        actor.guard = 0
        if move == "feint":
            target.guard = 0
        target.hp = max(0, target.hp - dmg)
        lines.append("HIT id=%s target=%s dmg=%d hp=%d tick=%d" %
                     (actor.id, target.id, dmg, target.hp, tick))
        if dmg >= HEAVY_HIT:
            lines.append("ALERT heavy_hit id=%s target=%s dmg=%d" % (actor.id, target.id, dmg))
        if target.hp == 0:
            target.status = STATUS_DEFEATED
            actor.status = STATUS_READY
            actor.wins += 1
            self.registry.close_duel(actor.id)
            lines.append("WINNER id=%s loser=%s rounds=%d" % (actor.id, target.id, tick))
        elif target.pct_hp() <= LOW_HP_PCT:
            lines.append("ALERT low_hp id=%s hp=%d pct=%d" % (target.id, target.hp, target.pct_hp()))
        return lines

    def rollback(self, tokens: Dict[str, str]) -> List[str]:
        require_pairs(tokens, ("n",), ("n",))
        count = decode_int(tokens["n"], 1, 10 ** 6)
        depth = self.journal.rollback(self.registry, count)
        return ["OK ROLLBACK n=%d seq=%d" % (count, depth)]
