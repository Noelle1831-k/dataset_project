"""Stateful strategy operations, combat policy, and rollback handling."""

from lexer import (ProtocolError, BAD_ARG, BAD_RANGE, BAD_TYPE, allow_only,
                   optional_int, required_int, text_arg)
from domain import (MAX_GOLD, build_territory, combat_defense, defense_bp,
                    train_cost)
from registry import Registry, DUPLICATE
from journal import JournalLog

NO_HISTORY = "NO_HISTORY"


class OperationEngine:
    """Apply validated commands to one registry and its journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.turn = 0

    def init(self, args):
        """Reset the world and return the canonical acknowledgement."""
        allow_only(args, set())
        self.registry.clear()
        self.journal.clear()
        self.turn = 0
        return "OK INIT turn=0 territories=0"

    def register(self, args):
        """Register one validated province and journal the prior state."""
        territory = build_territory(args)
        if self.registry.has(territory.tid):
            raise ProtocolError(DUPLICATE, territory.tid)
        self.journal.capture(self.registry, self.turn)
        self.registry.add(territory)
        return ("OK REGISTER id={} owner={} terrain={} turn={} total={}"
                .format(territory.tid, territory.owner, territory.terrain,
                        self.turn, self.registry.count()))

    def mobilize(self, args):
        """Train troops, raise forts, or develop income at one province."""
        allow_only(args, {"id", "mode", "troops"})
        tid = text_arg(args, "id")
        if "mode" not in args:
            raise ProtocolError(BAD_ARG, "missing mode")
        mode = args["mode"]
        territory = self.registry.require(tid)
        if mode == "train":
            amount = required_int(args, "troops", 1, 100000)
            cost = amount * train_cost(territory.terrain)
            if territory.gold < cost:
                raise ProtocolError(BAD_ARG, "insufficient gold")
            if territory.troops + amount > 1000000:
                raise ProtocolError(BAD_RANGE, "troop cap")
            self.journal.capture(self.registry, self.turn)
            territory.gold -= cost
            territory.troops += amount
            return ("OK MOBILIZE id={} mode=train troops={} gold={} cost={} "
                    "turn={}".format(tid, territory.troops, territory.gold,
                                     cost, self.turn))
        if mode == "fortify":
            allow_only(args, {"id", "mode"})
            if territory.fort >= 5:
                raise ProtocolError(BAD_ARG, "fort cap")
            cost = (territory.fort + 1) * 400
            if territory.gold < cost:
                raise ProtocolError(BAD_ARG, "insufficient gold")
            self.journal.capture(self.registry, self.turn)
            territory.fort += 1
            territory.gold -= cost
            return ("OK MOBILIZE id={} mode=fortify fort={} gold={} cost={} "
                    "turn={}".format(tid, territory.fort, territory.gold,
                                     cost, self.turn))
        if mode == "develop":
            allow_only(args, {"id", "mode"})
            if territory.develop >= 5:
                raise ProtocolError(BAD_ARG, "develop cap")
            cost = (territory.develop + 1) * 600
            if territory.gold < cost:
                raise ProtocolError(BAD_ARG, "insufficient gold")
            self.journal.capture(self.registry, self.turn)
            territory.develop += 1
            territory.income += 150
            territory.gold -= cost
            return ("OK MOBILIZE id={} mode=develop develop={} income={} "
                    "gold={} cost={} turn={}".format(tid, territory.develop,
                                                     territory.income,
                                                     territory.gold, cost,
                                                     self.turn))
        raise ProtocolError(BAD_ARG, "mode " + mode)

    def march(self, args):
        """Resolve a deterministic attack, then advance one economic turn."""
        allow_only(args, {"from", "to", "troops"})
        source_id = text_arg(args, "from")
        target_id = text_arg(args, "to")
        committed = required_int(args, "troops", 1, 1000000)
        if source_id == target_id:
            raise ProtocolError(BAD_ARG, "same territory")
        source = self.registry.require(source_id)
        target = self.registry.require(target_id)
        if source.owner == target.owner:
            raise ProtocolError(BAD_ARG, "friendly territory")
        if committed > source.troops:
            raise ProtocolError(BAD_RANGE, "committed")
        self.journal.capture(self.registry, self.turn)
        attack_power = committed * 100
        defend_power = (combat_defense(target) * defense_bp(target.terrain)
                        // 10000)
        source.troops -= committed
        if attack_power > defend_power:
            losses = defend_power * committed // (attack_power + defend_power)
            survivors = committed - losses
            target.owner = source.owner
            target.troops = survivors
            target.defense = target.defense // 2
            target.fort = max(0, target.fort - 1)
            result = "WIN"
            tail = "survivors={} captured=1".format(survivors)
        else:
            defender_loss = (attack_power * target.troops
                             // (defend_power + attack_power))
            target.troops = max(0, target.troops - defender_loss)
            target.defense = max(0, target.defense - defender_loss // 4)
            result = "REPEL"
            tail = "defender_loss={} captured=0".format(defender_loss)
        self.turn += 1
        self.apply_income()
        return ("OK MARCH result={} from={} to={} committed={} {} turn={}"
                .format(result, source_id, target_id, committed, tail,
                        self.turn))

    def apply_income(self):
        """Credit non-negative province income into capped treasuries."""
        for territory in self.registry.items.values():
            territory.gold = min(MAX_GOLD, territory.gold + territory.income)

    def inspect(self, args):
        """Read one province without changing the world."""
        allow_only(args, {"id"})
        return self.registry.require(text_arg(args, "id"))

    def rollback(self, args):
        """Atomically restore the oldest image among the last n mutations."""
        allow_only(args, {"n"})
        frame = self.journal.undo(args)
        if frame is None:
            raise ProtocolError(NO_HISTORY, "rollback")
        turn, items = frame
        self.registry.restore(items)
        self.turn = turn
        return ("OK ROLLBACK turn={} territories={}"
                .format(self.turn, self.registry.count()))
