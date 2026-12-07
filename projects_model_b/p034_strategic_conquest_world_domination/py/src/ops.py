"""Stateful conquest operations: economy, battles, ticks and undo."""

from domain import (CAPITAL, OWNER_PLAYER, build_world, capacity,
                    terrain_def, validate_territory)
from journal import JournalLog
from lexer import LexError, int_arg
from metrics import render_territory
from registry import Registry


class OpResult:
    """Uniform handler result: ok flag, error code, canonical output lines."""

    __slots__ = ("ok", "code", "lines")

    def __init__(self, ok, code="", lines=None):
        self.ok = ok
        self.code = code
        self.lines = lines or []


def ok(*lines):
    return OpResult(True, "", list(lines))


def err(code):
    return OpResult(False, code)


def id_arg(args, key):
    if key not in args:
        raise LexError("MISSING_ARG")
    return args[key].upper()


def faction_name(args):
    if "name" not in args:
        raise LexError("MISSING_ARG")
    raw = args["name"]
    if not 1 <= len(raw) <= 16:
        raise LexError("BAD_ARG")
    for ch in raw:
        if not (ch.isalnum() or ch in "_-"):
            raise LexError("BAD_ARG")
    return raw.upper()


class Engine:
    """Mutable game state plus journaled command handlers."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.gold = 0
        self.turn = 0
        self.faction = ""
        self.initialized = False

    def snapshot(self):
        return {"faction": self.faction, "gold": self.gold, "turn": self.turn,
                "initialized": self.initialized,
                "registry": self.registry.clone()}

    def restore(self, snap):
        self.registry = snap["registry"].clone()
        self.faction = snap["faction"]
        self.gold = snap["gold"]
        self.turn = snap["turn"]
        self.initialized = snap["initialized"]

    def record(self, label):
        self.journal.push(label, self.snapshot())

    def init(self, args):
        if self.initialized:
            return err("ALREADY_INIT")
        name = faction_name(args)
        self.record("INIT")
        self.registry = Registry(build_world())
        if not all(validate_territory(t) for t in self.registry.all()):
            return err("CORRUPT")
        self.faction = name
        self.gold = 40
        self.turn = 0
        self.initialized = True
        return ok(f"OK INIT faction={name} territories={len(self.registry.order)} "
                  f"gold={self.gold}")

    def recruit(self, args):
        if not self.initialized:
            return err("NOT_INIT")
        troops = int_arg(args, "troops", 1, 60)
        capital = self.registry.get(CAPITAL)
        if capital is None or capital.owner != OWNER_PLAYER:
            return err("NOT_OWNED")
        if capital.troops + troops > capacity(capital):
            return err("CAPACITY")
        cost = troops * 2
        if self.gold < cost:
            return err("NO_GOLD")
        self.record("RECRUIT")
        self.gold -= cost
        capital.troops += troops
        return ok(f"OK RECRUIT troops={troops} gold={self.gold} "
                  f"capital_troops={capital.troops}")

    def fortify(self, args):
        if not self.initialized:
            return err("NOT_INIT")
        tid = id_arg(args, "territory")
        points = int_arg(args, "points", 1, 10)
        target = self.registry.get(tid)
        if target is None:
            return err("NOT_FOUND")
        if target.owner != OWNER_PLAYER:
            return err("NOT_OWNED")
        if target.fort + points > 10:
            return err("MAX_FORT")
        cost = points * 3
        if self.gold < cost:
            return err("NO_GOLD")
        self.record("FORTIFY")
        self.gold -= cost
        target.fort += points
        return ok(f"OK FORTIFY territory={tid} fort={target.fort} gold={self.gold}")

    def march(self, args):
        if not self.initialized:
            return err("NOT_INIT")
        src_id = id_arg(args, "from")
        dst_id = id_arg(args, "to")
        troops = int_arg(args, "troops", 1, 400)
        if src_id == dst_id:
            return err("SAME_TERR")
        src = self.registry.get(src_id)
        dst = self.registry.get(dst_id)
        if src is None or dst is None:
            return err("NOT_FOUND")
        if src.owner != OWNER_PLAYER:
            return err("NOT_OWNED")
        if src.troops < troops:
            return err("NO_TROOPS")
        self.record("MARCH")
        src.troops -= troops
        if dst.owner == OWNER_PLAYER:
            dst.troops += troops
            return ok(f"OK MARCH result=MOVE from={src_id} to={dst_id} "
                      f"committed={troops} source_troops={src.troops} "
                      f"target_troops={dst.troops}")
        defense = (dst.troops * terrain_def(dst.terrain)) // 100 + dst.fort * 25
        attack = troops * 100
        if attack >= defense:
            losses = defense // 100
            if losses >= troops:
                losses = troops - 1
            survivors = troops - losses
            dst.owner = OWNER_PLAYER
            dst.troops = survivors
            dst.fort = 0
            return ok(f"OK MARCH result=WIN from={src_id} to={dst_id} "
                      f"committed={troops} losses={losses} survivors={survivors} "
                      f"owner=PLAYER fort=0")
        survivors = troops // 2
        losses = troops - survivors
        src.troops += survivors
        dst.troops = max(0, dst.troops - attack // 300)
        return ok(f"OK MARCH result=LOSS from={src_id} to={dst_id} "
                  f"committed={troops} losses={losses} survivors={survivors} "
                  f"defender_troops={dst.troops}")

    def tick(self, args):
        if not self.initialized:
            return err("NOT_INIT")
        turns = int_arg(args, "turns", 1, 20)
        self.record("TICK")
        income = 0
        for _step in range(turns):
            for territory in self.registry.owned():
                gain = territory.resource * 2
                income += gain
                self.gold += gain
                territory.troops = min(capacity(territory), territory.troops + 1)
            self.turn += 1
        return ok(f"OK TICK turns={turns} income={income} gold={self.gold} "
                  f"turn={self.turn} troops={self.registry.total_troops()}")

    def rollback(self, args):
        if not self.initialized:
            return err("NOT_INIT")
        steps = int_arg(args, "steps", 1, 64)
        snap = self.journal.rollback(steps)
        if snap is None:
            return err("NO_HISTORY")
        self.restore(snap)
        return ok(f"OK ROLLBACK steps={steps} turn={self.turn} gold={self.gold} "
                  f"journal={len(self.journal)}")

    def inspect(self, args):
        if not self.initialized:
            return err("NOT_INIT")
        target = self.registry.get(id_arg(args, "territory"))
        if target is None:
            return err("NOT_FOUND")
        return ok(render_territory(target))
