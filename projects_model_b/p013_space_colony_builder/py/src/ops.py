"""Stateful colony operations with policy and resource validation."""
from domain import PLANETS, STRUCTURES, MAX_LEVEL, colony_capacity, colony_score, create_colony, invariants_hold, structure_level


def _ok(text):
    return ("OK", text)


def _err(code):
    return (code, None)


class OperationEngine:
    """Executes every mutating colony command against a repository."""

    def __init__(self, repo, journal):
        self.repo = repo
        self.journal = journal

    def found(self, ident, planet):
        if self.repo.find(ident) is not None:
            return _err("DUPLICATE")
        if planet not in PLANETS:
            return _err("PLANET")
        colony = create_colony(ident, planet)
        self.repo.add(colony)
        return _ok(f"FOUND id={ident} planet={planet} tick=0 score={colony_score(colony)}")

    def build(self, ident, kind):
        colony = self.repo.find(ident)
        if colony is None:
            return _err("NOT_FOUND")
        if kind not in STRUCTURES:
            return _err("STRUCTURE")
        current = structure_level(colony, kind)
        if current >= MAX_LEVEL:
            return _err("MAX_LEVEL")
        base = STRUCTURES[kind]
        credits = base["credits"] * (current + 1)
        minerals = base["minerals"] * (current + 1)
        if colony.credits < credits or colony.minerals < minerals:
            return _err("RESOURCES")
        self.journal.record(colony)
        colony.credits -= credits
        colony.minerals -= minerals
        if current == 0:
            colony.structures.append({"type": kind, "level": 1})
        else:
            for entry in colony.structures:
                if entry["type"] == kind:
                    entry["level"] += 1
        if not invariants_hold(colony):
            return _err("ARG")
        return _ok(
            f"BUILD id={ident} structure={kind} level={current + 1} "
            f"credits={colony.credits} minerals={colony.minerals}"
        )

    def advance(self, ident, ticks):
        colony = self.repo.find(ident)
        if colony is None:
            return _err("NOT_FOUND")
        self.journal.record(colony)
        for _ in range(ticks):
            farm = structure_level(colony, "farm")
            habitat = structure_level(colony, "habitat")
            extractor = structure_level(colony, "extractor")
            lab = structure_level(colony, "lab")
            solar = structure_level(colony, "solar")
            colony.food += farm * 8 - colony.pop // 10
            colony.oxygen += habitat * 5 - colony.pop // 12
            colony.minerals += extractor * (8 + PLANETS[colony.planet]["mineral"])
            colony.credits += solar * 12 + colony.pop // 10
            colony.research += lab * 6 + colony.pop // 25
            if colony.food < 0:
                colony.food = 0
                colony.pop = max(0, colony.pop - 2)
            if colony.oxygen < 0:
                colony.oxygen = 0
                colony.pop = max(0, colony.pop - 2)
            capacity = colony_capacity(colony)
            if colony.food >= 6 and colony.oxygen >= 6 and colony.pop < capacity:
                colony.pop = min(capacity, colony.pop + 2)
            colony.tick += 1
        if not invariants_hold(colony):
            return _err("ARG")
        return _ok(
            f"ADVANCE id={ident} ticks={ticks} tick={colony.tick} pop={colony.pop} "
            f"food={colony.food} oxygen={colony.oxygen} score={colony_score(colony)}"
        )

    def demolish(self, ident, kind):
        colony = self.repo.find(ident)
        if colony is None:
            return _err("NOT_FOUND")
        level = structure_level(colony, kind)
        if level == 0:
            return _err("NOT_FOUND")
        base = STRUCTURES[kind]
        refund_credits = base["credits"] * level // 2
        refund_minerals = base["minerals"] * level // 4
        self.journal.record(colony)
        colony.credits += refund_credits
        colony.minerals += refund_minerals
        for entry in colony.structures:
            if entry["type"] == kind:
                entry["level"] -= 1
        colony.structures = [entry for entry in colony.structures if entry["level"] > 0]
        return _ok(
            f"DEMOLISH id={ident} structure={kind} level={level - 1} "
            f"credits={colony.credits} minerals={colony.minerals}"
        )

    def undo(self, ident):
        if self.repo.find(ident) is None:
            return _err("NOT_FOUND")
        restored = self.journal.undo(self.repo, ident)
        if restored is None:
            return _err("EMPTY")
        return _ok(f"UNDO id={ident} tick={restored.tick} score={colony_score(restored)}")
