"""Stateful combat, objective pressure and rollback operations."""
import domain


class OperationEngine:
    """Applies validated commands with snapshot-first mutation."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def initialize(self, callsign, team, weapon, hp, armor):
        """Create a combatant and journal its insertion."""
        if callsign in self.registry.units:
            return {"ok": False, "code": "ERR DUPLICATE"}
        unit = domain.create_unit(callsign, team, weapon, hp, armor)
        if unit is None:
            return {"ok": False, "code": "ERR ARG"}
        self.journal.capture(self.registry, "INIT")
        self.registry.add(unit)
        line = ("OK INIT unit=%s team=%s weapon=%s hp=%d armor=%d tick=%d"
                % (unit.callsign, unit.team, unit.weapon, unit.hp,
                   unit.armor, self.registry.tick))
        return {"ok": True, "lines": [line]}

    def engage(self, attacker_id, target_id, tactic):
        """Resolve one deterministic attack in integer basis points."""
        if not self.registry.units:
            return {"ok": False, "code": "ERR EMPTY"}
        attacker = self.registry.get(attacker_id)
        target = self.registry.get(target_id)
        if attacker is None or target is None:
            return {"ok": False, "code": "ERR NOT_FOUND"}
        if attacker.callsign == target.callsign:
            return {"ok": False, "code": "ERR SELF_TARGET"}
        if attacker.status != domain.STATUS_ACTIVE:
            return {"ok": False, "code": "ERR INACTIVE"}
        if target.status != domain.STATUS_ACTIVE:
            return {"ok": False, "code": "ERR INACTIVE"}
        if attacker.team == target.team:
            return {"ok": False, "code": "ERR SAME_TEAM"}
        base = domain.WEAPON_BASE[attacker.weapon]
        tactic_bps = domain.TACTIC_BPS[tactic]
        armor_bps = 10000 - target.armor * 100
        raw = base * tactic_bps // 10000
        raw = raw * armor_bps // 10000
        damage = raw if raw > 1 else 1
        if damage > target.hp:
            damage = target.hp
        self.journal.capture(self.registry, "ENGAGE")
        target.hp -= damage
        attacker.damage += damage
        if target.hp == 0:
            target.status = domain.STATUS_DOWN
            attacker.kills += 1
        self.registry.tick += 1
        line = ("HIT attacker=%s target=%s tactic=%s damage=%d hp_left=%d "
                "status=%s tick=%d" % (attacker.callsign, target.callsign,
                tactic, damage, target.hp, target.status, self.registry.tick))
        return {"ok": True, "lines": [line]}

    def secure(self, callsign, zone_name):
        """Shift signed objective pressure toward the acting team."""
        if not self.registry.units:
            return {"ok": False, "code": "ERR EMPTY"}
        unit = self.registry.get(callsign)
        if unit is None:
            return {"ok": False, "code": "ERR NOT_FOUND"}
        if unit.status != domain.STATUS_ACTIVE:
            return {"ok": False, "code": "ERR INACTIVE"}
        zone = self.registry.zones[zone_name]
        rate = domain.WEAPON_RATE[unit.weapon]
        self.journal.capture(self.registry, "SECURE")
        direction = rate if unit.team == "ALPHA" else -rate
        pressure = zone["pressure"] + direction
        if pressure > 100:
            pressure = 100
        if pressure < -100:
            pressure = -100
        zone["pressure"] = pressure
        zone["holder"] = domain.zone_holder(pressure)
        unit.last_zone = zone_name
        self.registry.tick += 1
        line = ("SECURE unit=%s zone=%s team=%s pressure=%d holder=%s "
                "tick=%d" % (unit.callsign, zone_name, unit.team, pressure,
                zone["holder"], self.registry.tick))
        return {"ok": True, "lines": [line]}

    def rollback(self, steps):
        """Replay history backward without leaving partial mutations."""
        snapshot = self.journal.replay(steps)
        if snapshot is None:
            return {"ok": False, "code": "ERR ROLLBACK"}
        self.registry.restore(snapshot)
        line = ("OK ROLLBACK steps=%d tick=%d units=%d"
                % (steps, self.registry.tick, len(self.registry.units)))
        return {"ok": True, "lines": [line]}

    def status_line(self):
        """Render compact state used by QUERY and recovery diagnostics."""
        zones_a = 0
        zones_b = 0
        for zone in self.registry.zones.values():
            if zone["holder"] == "ALPHA":
                zones_a += 1
            elif zone["holder"] == "BETA":
                zones_b += 1
        return ("STATE tick=%d units=%d active=%d zones_alpha=%d "
                "zones_beta=%d history=%d" % (self.registry.tick,
                len(self.registry.units), self.registry.active_count(),
                zones_a, zones_b, self.journal.count()))
