"""Stateful mission operations and policy alerts."""
from domain import BODIES, MODES, UPGRADE_COSTS, build_mission, deep_damage, route_cost, scan_gain
from lexer import ParseError, allow_only, int_arg, mission_id, text_arg


class OpError(Exception):
    """Domain-level failure with a protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class OperationEngine:
    """Applies validated mutations to a registry and its journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _mission(self, mid):
        mission = self.registry.get(mid)
        if mission is None:
            raise OpError("NOT_FOUND")
        return mission

    def _record(self):
        self.journal.record(self.registry.snapshot())

    def _reserve_alerts(self, mission):
        lines = []
        if mission.fuel <= 20:
            mission.alerts += 1
            lines.append(f"ALERT LOW_FUEL id={mission.mid} fuel={mission.fuel}")
        if mission.hull <= 20:
            mission.alerts += 1
            lines.append(f"ALERT LOW_HULL id={mission.mid} hull={mission.hull}")
        return lines

    def init(self, options):
        """Create a new explorer if its identifier is unused."""
        allow_only(options, {"id", "fuel", "hull", "credits", "at"})
        mid = mission_id(options)
        fuel = int_arg(options, "fuel", 0, 400)
        hull = int_arg(options, "hull", 1, 100)
        credits = int_arg(options, "credits", 0, 5000)
        at = text_arg(options, "at", BODIES, maximum=10)
        if self.registry.get(mid) is not None:
            raise OpError("DUP")
        self._record()
        mission = build_mission(mid, at, fuel, hull, credits)
        self.registry.add(mission)
        return [f"OK INIT id={mid} at={at} fuel={mission.fuel}/{mission.fuel_max}"]

    def move(self, options):
        """Travel between bodies using deterministic route fuel costs."""
        allow_only(options, {"id", "to"})
        mid = mission_id(options)
        target = text_arg(options, "to", BODIES, maximum=10)
        mission = self._mission(mid)
        cost = route_cost(mission.at, target)
        if cost > mission.fuel:
            raise OpError("FUEL")
        origin = mission.at
        self._record()
        mission.at = target
        mission.fuel -= cost
        lines = [f"OK MOVE id={mid} from={origin} to={target} cost={cost} fuel={mission.fuel}/{mission.fuel_max}"]
        lines.extend(self._reserve_alerts(mission))
        return lines

    def scan(self, options):
        """Run an orbital, landing or deep scientific scan."""
        allow_only(options, {"id", "mode"})
        mid = mission_id(options)
        mode = text_arg(options, "mode", MODES, maximum=6)
        mission = self._mission(mid)
        if mode == "DEEP" and mission.hull < 10:
            raise OpError("HULL")
        self._record()
        gain = scan_gain(mission.at, mode, mission.lab)
        mission.science += gain
        mission.scans += 1
        damage = deep_damage(mission.at) if mode == "DEEP" else 0
        if damage:
            mission.hull = max(1, mission.hull - damage)
        lines = [f"OK SCAN id={mid} body={mission.at} mode={mode} gain={gain} science={mission.science}"]
        if damage:
            lines.append(f"ALERT HULL_DAMAGE id={mid} damage={damage} hull={mission.hull}/{mission.hull_max}")
        lines.extend(self._reserve_alerts(mission))
        return lines

    def upgrade(self, options):
        """Spend credits on fuel, hull or laboratory capacity."""
        allow_only(options, {"id", "module"})
        mid = mission_id(options)
        module = text_arg(options, "module", UPGRADE_COSTS, maximum=5)
        mission = self._mission(mid)
        cost = UPGRADE_COSTS[module]
        if mission.credits < cost:
            raise OpError("CREDITS")
        self._record()
        mission.credits -= cost
        if module == "FUEL":
            mission.fuel_max += 30
            mission.fuel += 30
        elif module == "HULL":
            gain = min(25, 150 - mission.hull_max)
            mission.hull_max += gain
            mission.hull += gain
        else:
            mission.lab += 1
        level = mission.fuel_max if module == "FUEL" else mission.hull_max if module == "HULL" else mission.lab
        return [f"OK UPGRADE id={mid} module={module} level={level} credits={mission.credits}"]
