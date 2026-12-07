"""Stateful board operations, policy checks, and alert triggers."""

from domain import ACTIVE, BOARD_MAX, BOARD_MIN, FACTIONS, make_unit
from lexer import LexError, parse_id, parse_int, parse_token, require


class OperationEngine:
    """Apply validated mutations to a repository and journal."""

    def __init__(self, repository, journal):
        self.repo = repository
        self.journal = journal

    def initialize(self, fields):
        """Reset the board from a scenario declaration."""
        require(fields, ("name", "target"))
        name = parse_token(fields["name"])
        target = parse_int(fields["target"], 1, 10000)
        self.repo.reset(name, target)
        self.journal.clear()
        return [f"OK INIT name={name} target={target} units=0"]

    def deploy(self, fields):
        """Create one validated unit and snapshot the prior state."""
        require(fields, ("id", "faction", "x", "y", "power", "supply"))
        if not self.repo.initialized:
            raise LexError("NOT_INITIALIZED")
        uid = parse_id(fields["id"])
        faction = fields["faction"]
        if faction not in FACTIONS:
            raise LexError("BAD_ARG")
        x = parse_int(fields["x"], BOARD_MIN, BOARD_MAX)
        y = parse_int(fields["y"], BOARD_MIN, BOARD_MAX)
        power = parse_int(fields["power"], 1, 1000)
        supply = parse_int(fields["supply"], 0, 1000)
        if self.repo.exists(uid):
            raise LexError("DUPLICATE_ID")
        unit = make_unit(uid, faction, x, y, power, supply)
        self.journal.record("DEPLOY", self.repo.snapshot())
        self.repo.add(unit)
        return [f"OK DEPLOY id={uid} faction={faction} x={x} y={y} "
                f"power={power} supply={supply}"]

    def move(self, fields):
        """Translate an active unit, spending its supply budget."""
        require(fields, ("id", "dx", "dy", "cost"))
        uid = parse_id(fields["id"])
        unit = self.repo.get(uid)
        if unit is None:
            raise LexError("NOT_FOUND")
        if not unit.can_act():
            raise LexError("UNIT_ROUTED")
        dx = parse_int(fields["dx"], -50, 50)
        dy = parse_int(fields["dy"], -50, 50)
        cost = parse_int(fields["cost"], 0, 1000)
        nx = unit.x + dx
        ny = unit.y + dy
        if nx < BOARD_MIN or nx > BOARD_MAX:
            raise LexError("BOUNDS")
        if ny < BOARD_MIN or ny > BOARD_MAX:
            raise LexError("BOUNDS")
        if cost > unit.supply:
            raise LexError("INSUFFICIENT_SUPPLY")
        self.journal.record("MOVE", self.repo.snapshot())
        unit.x = nx
        unit.y = ny
        unit.supply -= cost
        self.repo.mutations += 1
        lines = [f"OK MOVE id={uid} x={nx} y={ny} supply={unit.supply}"]
        if unit.supply <= 10:
            lines.append(f"ALERT type=LOW_SUPPLY id={uid} "
                         f"supply={unit.supply}")
        return lines

    def engage(self, fields):
        """Resolve deterministic combat from power, supply, and distance."""
        require(fields, ("attacker", "defender"))
        attacker_id = parse_id(fields["attacker"])
        defender_id = parse_id(fields["defender"])
        if attacker_id == defender_id:
            raise LexError("BAD_ARG")
        attacker = self.repo.get(attacker_id)
        defender = self.repo.get(defender_id)
        if attacker is None or defender is None:
            raise LexError("NOT_FOUND")
        if not attacker.can_act() or not defender.can_act():
            raise LexError("UNIT_ROUTED")
        distance = abs(attacker.x - defender.x) + abs(attacker.y - defender.y)
        damage = max(1, (attacker.power * 100) // (100 + distance)
                     + attacker.supply // 25)
        supply_cost = min(attacker.supply, 10 + attacker.power // 20)
        self.journal.record("ENGAGE", self.repo.snapshot())
        attacker.supply -= supply_cost
        defender.power = max(0, defender.power - damage)
        defender.status = ACTIVE if defender.power > 0 else "ROUTED"
        self.repo.mutations += 1
        lines = [f"OK ENGAGE attacker={attacker_id} defender={defender_id} "
                 f"damage={damage} defender_power={defender.power} "
                 f"defender_status={defender.status} "
                 f"attacker_supply={attacker.supply}"]
        if defender.status != ACTIVE:
            lines.append(f"ALERT type=ROUTED id={defender_id}")
        return lines

    def rollback(self, fields):
        """Restore a prior image and remove the replayed journal suffix."""
        require(fields, ("steps",))
        steps = parse_int(fields["steps"], 1, 100)
        entry = self.journal.rewind(steps)
        if entry is None:
            raise LexError("NOT_ENOUGH_HISTORY")
        self.repo.restore(entry.state)
        return [f"OK ROLLBACK steps={steps} units={len(self.repo.units)}"]
