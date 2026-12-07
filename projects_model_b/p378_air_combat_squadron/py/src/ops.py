"""Stateful squadron operations and their policy guards."""
from domain import engage_effect, make_unit, supply_effect
from lexer import parse_ident, parse_int, parse_role


class CommandError(Exception):
    """Carries a stable CLI error code without a stack trace."""
    def __init__(self, code):
        super().__init__(code)
        self.code = code


class OperationEngine:
    """Applies deploy/engage/supply rules against a shared repository."""

    def __init__(self, repo, journal):
        self.repo = repo
        self.journal = journal

    def deploy(self, args):
        """Create one aircraft after shape, range and uniqueness checks."""
        if len(args) != 5:
            raise CommandError("SYNTAX")
        try:
            ident = parse_ident(args[0])
            role = parse_role(args[1])
            hp = parse_int(args[2], 1, 120)
            fuel = parse_int(args[3], 0, 100)
            ammo = parse_int(args[4], 0, 40)
        except ValueError:
            raise CommandError("ARG")
        if self.repo.get(ident) is not None:
            raise CommandError("DUP")
        self.journal.record(self.repo, "DEPLOY")
        unit = make_unit(ident, role, hp, fuel, ammo)
        if not self.repo.add(unit):
            raise CommandError("DUP")
        self.repo.bump()
        return [f"OK DEPLOY id={unit.ident} role={unit.role} hp={unit.hp} fuel={unit.fuel} ammo={unit.ammo} score=0 status={unit.status}"]

    def engage(self, args):
        """Run one sortie, consuming stores and applying deterministic damage."""
        if len(args) != 2:
            raise CommandError("SYNTAX")
        try:
            ident = parse_ident(args[0])
            threat = parse_int(args[1], 1, 5)
        except ValueError:
            raise CommandError("ARG")
        unit = self.repo.get(ident)
        if unit is None:
            raise CommandError("NOT_FOUND")
        if unit.status == "DOWN":
            raise CommandError("DOWN")
        if unit.fuel < threat:
            raise CommandError("FUEL")
        if unit.ammo < 2:
            raise CommandError("AMMO")
        self.journal.record(self.repo, "ENGAGE")
        gain = engage_effect(unit, threat)
        self.repo.bump()
        self.repo.sorties += 1
        return [f"OK ENGAGE id={unit.ident} threat={threat} gain={gain} score={unit.score} hp={unit.hp} fuel={unit.fuel} ammo={unit.ammo} status={unit.status}"]

    def supply(self, args):
        """Replenish capped stores for an aircraft that is not down."""
        if len(args) != 3:
            raise CommandError("SYNTAX")
        try:
            ident = parse_ident(args[0])
            fuel = parse_int(args[1], 0, 100)
            ammo = parse_int(args[2], 0, 40)
        except ValueError:
            raise CommandError("ARG")
        if fuel == 0 and ammo == 0:
            raise CommandError("ARG")
        unit = self.repo.get(ident)
        if unit is None:
            raise CommandError("NOT_FOUND")
        if unit.status == "DOWN":
            raise CommandError("DOWN")
        self.journal.record(self.repo, "SUPPLY")
        supply_effect(unit, fuel, ammo)
        self.repo.bump()
        return [f"OK SUPPLY id={unit.ident} fuel={unit.fuel} ammo={unit.ammo} status={unit.status}"]
