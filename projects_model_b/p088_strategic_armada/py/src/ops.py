"""Stateful fleet operations, policies, and engagement rules."""
from __future__ import annotations
from domain import class_factor, make_ship, registration_cost, upgrade_cost, upgrade_value
from lexer import InputError, parse_identifier, parse_int
from journal import JournalLog
from registry import Registry

START_FUNDS = 6000
START_FUEL = 4000

class OperationEngine:
    """Coordinates resources, entities, and the journal."""
    def __init__(self, registry: Registry, journal: JournalLog) -> None:
        self.registry = registry
        self.journal = journal
        self.funds = START_FUNDS
        self.fuel = START_FUEL
        self.turn = 0

    def snapshot(self) -> dict:
        """Capture all mutable state needed for rewind."""
        return {"ships": self.registry.export(), "funds": self.funds,
                "fuel": self.fuel, "turn": self.turn}

    def restore(self, state: dict) -> None:
        """Apply a captured state atomically."""
        self.registry.import_snapshot(state["ships"])
        self.funds = state["funds"]
        self.fuel = state["fuel"]
        self.turn = state["turn"]

    def save(self, label: str) -> None:
        """Record a checkpoint immediately before mutation."""
        self.journal.record(self.snapshot(), label)

    def register(self, args: list[str]) -> list[str]:
        """Commission a new ship under budget and capacity policy."""
        if len(args) != 5:
            raise InputError("SYNTAX")
        ship = make_ship(args[0], args[1], args[2], args[3], args[4])
        cost = registration_cost(ship.cls, ship.attack, ship.shield, ship.speed)
        if cost > self.funds:
            raise InputError("FUNDS")
        self.save("REGISTER")
        self.registry.add(ship)
        self.funds -= cost
        self.turn += 1
        return [f"OK REGISTER {ship.ident} {self.funds}"]

    def upgrade(self, args: list[str]) -> list[str]:
        """Requisition one stat increase with exact integer cost."""
        if len(args) != 3:
            raise InputError("SYNTAX")
        ident = parse_identifier(args[0])
        ship = self.registry.lookup(ident)
        if ship.status == "destroyed":
            raise InputError("STATE")
        stat = args[1].lower()
        delta = parse_int(args[2], 1, 99)
        value = upgrade_value(ship, stat, delta)
        cost = upgrade_cost(ship, stat, delta)
        if cost > self.funds:
            raise InputError("FUNDS")
        self.save("UPGRADE")
        setattr(ship, stat, value)
        self.funds -= cost
        self.turn += 1
        return [f"OK UPGRADE {ident} {stat} {value} {self.funds}"]

    def deploy(self, args: list[str]) -> list[str]:
        """Send a ready ship to a sector using fuel policy."""
        if len(args) != 3:
            raise InputError("SYNTAX")
        ship = self.registry.lookup(parse_identifier(args[0]))
        sector = parse_int(args[1], 1, 12)
        threat = parse_int(args[2], 0, 5)
        if ship.status != "ready":
            raise InputError("STATE")
        cost = ship.speed * 3 + threat * 10
        if cost > self.fuel:
            raise InputError("FUEL")
        self.save("DEPLOY")
        ship.status = "deployed"
        ship.sector = sector
        ship.threat = threat
        self.fuel -= cost
        self.turn += 1
        return [f"OK DEPLOY {ship.ident} {sector} {self.fuel}"]

    def engage(self, args: list[str]) -> list[str]:
        """Resolve one deterministic same-sector exchange."""
        if len(args) != 2:
            raise InputError("SYNTAX")
        attacker = self.registry.lookup(parse_identifier(args[0]))
        target = self.registry.lookup(parse_identifier(args[1]))
        if attacker.ident == target.ident or attacker.status != "deployed" or target.status != "deployed":
            raise InputError("STATE")
        if attacker.sector != target.sector:
            raise InputError("STATE")
        self.save("ENGAGE")
        attack_score = attacker.attack * 100 + attacker.speed * 10 + attacker.threat * 50
        defense = target.shield * 70 + target.speed * 10 + class_factor(target.cls) * 20
        raw = attack_score - defense
        damage = 1 if raw <= 0 else (raw + 99) // 100
        counter_raw = target.attack * 60 + target.speed * 10 - attacker.shield * 40
        counter = 0 if counter_raw <= 0 else (counter_raw + 199) // 200
        target.hull -= damage
        attacker.hull -= counter
        if target.hull <= 0:
            target.hull = 0
            target.status = "destroyed"
            target.sector = 0
            target.threat = 0
            self.funds += class_factor(target.cls) * 100
        if attacker.hull <= 0:
            attacker.hull = 0
            attacker.status = "destroyed"
            attacker.sector = 0
            attacker.threat = 0
        attacker.kills += 1 if target.status == "destroyed" else 0
        self.turn += 1
        return [f"OK ENGAGE {attacker.ident} {target.ident} dmg={damage} counter={counter} "
                f"targetHull={target.hull} attackerHull={attacker.hull} funds={self.funds}"]

    def rollback(self, args: list[str]) -> list[str]:
        """Rewind up to the requested number of mutation snapshots."""
        if len(args) != 1:
            raise InputError("SYNTAX")
        steps = parse_int(args[0], 1, 20)
        before = self.journal.size()
        if before == 0:
            raise InputError("EMPTY")
        actual = self.journal.rewind(steps, self.restore)
        return [f"OK ROLLBACK {actual} turn={self.turn} ships={self.registry.count()}"]
