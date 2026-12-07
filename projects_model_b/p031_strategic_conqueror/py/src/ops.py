"""Stateful conquest operations and policy validation with rollback support."""
import domain
import lexer


class OperationEngine:
    """Applies INIT, MARCH, RECRUIT and ROLLBACK to shared state."""

    def __init__(self, registry, journal, empire=None):
        self.registry = registry
        self.journal = journal
        self.empire = empire or domain.Empire()
        self.ready = False

    def ensure_ready(self):
        """Guard every campaign command except INIT."""
        return None if self.ready else "ERR NO_INIT"

    def _frame(self):
        return {"world": self.registry.snapshot(),
                "empire": (self.empire.gold, self.empire.troops,
                           self.empire.capacity, self.empire.turn,
                           self.empire.captured)}

    def init(self, fields):
        """Reset resources and build the deterministic regional roster."""
        regions, err = lexer.int_field(fields, "regions", None, 1, domain.MAX_REGIONS)
        if err:
            return err
        gold, err = lexer.int_field(fields, "gold", None, 0, domain.MAX_GOLD)
        if err:
            return err
        troops, err = lexer.int_field(fields, "troops", None, 0, domain.MAX_TROOPS)
        if err:
            return err
        capacity, err = lexer.int_field(fields, "capacity", max(10_000, troops),
                                        1, domain.MAX_TROOPS)
        if err:
            return err
        if capacity < troops:
            return "ERR ARG_RANGE"
        self.registry.reset(regions)
        self.empire.gold = gold
        self.empire.troops = troops
        self.empire.capacity = capacity
        self.empire.turn = 0
        self.empire.captured = 0
        self.journal.clear()
        self.ready = True
        return (f"INIT REGIONS={regions} GOLD={gold} TROOPS={troops} "
                f"CAPACITY={capacity}")

    def march(self, fields):
        """Resolve one deterministic assault and journal the pre-state."""
        if not self.ready:
            return "ERR NO_INIT"
        region, err = lexer.int_field(fields, "region", None, 1, domain.MAX_REGIONS)
        if err:
            return err
        committed, err = lexer.int_field(fields, "troops", None, 1, domain.MAX_TROOPS)
        if err:
            return err
        if committed > self.empire.troops:
            return "ERR TROOPS"
        target = self.registry.get(region)
        if target is None:
            return "ERR NOT_FOUND"
        if target.owner == 1:
            return "ERR OWNED"
        self.journal.record(self._frame())
        attack = committed * 100
        defense = target.power()
        spoils = 0
        if attack > defense:
            lost = min(committed, defense // 100 + 1)
            spoils = target.value * 2
            target.owner = 1
            self.empire.gold += spoils
            self.empire.captured += 1
            result = "captured"
        else:
            lost = min(committed, committed // 2 + 1)
            result = "repelled"
        self.empire.troops -= lost
        self.empire.turn += 1
        return (f"MARCH RESULT={result} REGION={region} LOST={lost} GAIN={spoils} "
                f"TROOPS={self.empire.troops} GOLD={self.empire.gold}")

    def recruit(self, fields):
        """Buy troops at a fixed integer gold cost."""
        if not self.ready:
            return "ERR NO_INIT"
        amount, err = lexer.int_field(fields, "troops", None, 1, domain.MAX_TROOPS)
        if err:
            return err
        room = self.empire.capacity - self.empire.troops
        if amount > room:
            return "ERR CAPACITY"
        cost = amount * domain.RECRUIT_COST
        if cost > self.empire.gold:
            return "ERR GOLD"
        self.journal.record(self._frame())
        self.empire.troops += amount
        self.empire.gold -= cost
        self.empire.turn += 1
        return (f"RECRUIT ADDED={amount} COST={cost} TROOPS={self.empire.troops} "
                f"GOLD={self.empire.gold}")

    def rollback(self, fields):
        """Restore one of the journaled pre-operation frames."""
        if not self.ready:
            return "ERR NO_INIT"
        steps, err = lexer.int_field(fields, "steps", None, 1, 128)
        if err:
            return err
        frame = self.journal.rewind(steps)
        if frame is None:
            return "ERR EMPTY_JOURNAL" if self.journal.size() == 0 else "ERR RANGE"
        self.registry.restore(frame["world"])
        gold, troops, capacity, turn, captured = frame["empire"]
        self.empire.gold = gold
        self.empire.troops = troops
        self.empire.capacity = capacity
        self.empire.turn = turn
        self.empire.captured = captured
        return (f"ROLLBACK STEPS={steps} TURN={turn} GOLD={gold} TROOPS={troops} "
                f"TERRITORIES={self.registry.count()}")
