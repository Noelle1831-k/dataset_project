"""Stateful civilization operations: construction, upgrades and ticks."""

from domain import (
    BASE_COST,
    DomainError,
    MAX_LEVEL,
    MAX_STRUCTURES,
    RES_KEYS,
    civ_score,
    happiness,
    new_structure,
    population,
    production,
    scaled_cost,
)

RES_CAP = 1_000_000_000


def resource_tail(state):
    """Render the four treasury counters for mutation output lines."""
    return " ".join("%s=%d" % (k, state["res"][k]) for k in RES_KEYS)


def add_resources(state, gains):
    """Credit a resource vector, clamping each counter at the treasury cap."""
    for key in RES_KEYS:
        state["res"][key] = min(RES_CAP, state["res"][key] + gains[key])


class OperationEngine:
    """Mutation surface bound to one state object and one registry."""

    def __init__(self, state, registry):
        self.state = state
        self.reg = registry

    def _pay(self, cost):
        for key in RES_KEYS:
            if self.state["res"][key] < cost[key]:
                raise DomainError("INSUFFICIENT", key)
        for key in RES_KEYS:
            self.state["res"][key] -= cost[key]

    def refresh(self, famine=0):
        """Recompute happiness after a structural or harvest change."""
        self.state["happiness"] = happiness(self.reg.all(), famine)
        return self.state["happiness"]

    def build(self, sid, stype):
        """Construct a level-1 structure after paying its base cost."""
        if self.reg.count() >= MAX_STRUCTURES:
            raise DomainError("RANGE", "structures")
        if self.reg.has(sid):
            raise DomainError("ALREADY_EXISTS", sid)
        self._pay(scaled_cost(stype, 1))
        self.reg.add(new_structure(sid, stype, 1))
        self.refresh()
        return "BUILD id=%s type=%s level=1 turn=%d %s" % (
            sid, stype, self.state["turn"], resource_tail(self.state),
        )

    def upgrade(self, sid):
        """Raise one structure level after paying the scaled cost."""
        st = self.reg.get(sid)
        if st["level"] >= MAX_LEVEL:
            raise DomainError("RANGE", "level")
        self._pay(scaled_cost(st["type"], st["level"] + 1))
        st["level"] += 1
        self.refresh()
        return "UPGRADE id=%s level=%d turn=%d %s" % (
            sid, st["level"], self.state["turn"], resource_tail(self.state),
        )

    def demolish(self, sid):
        """Remove a structure and refund half of its base cost per level."""
        st = self.reg.get(sid)
        base = BASE_COST[st["type"]]
        refund = {k: base[k] * st["level"] // 2 for k in RES_KEYS}
        self.reg.remove(sid)
        add_resources(self.state, refund)
        self.refresh()
        return "DEMOLISH id=%s refund_food=%d refund_wood=%d refund_stone=%d refund_gold=%d turn=%d %s" % (
            sid, refund["food"], refund["wood"], refund["stone"], refund["gold"],
            self.state["turn"], resource_tail(self.state),
        )

    def tick(self, turns):
        """Advance the simulation by a fixed number of turns."""
        events = []
        for _ in range(turns):
            for st in self.reg.all():
                add_resources(self.state, production(st, self.state["era"]))
            need = (population(self.reg.all()) + 2) // 4
            famine = 0
            if self.state["res"]["food"] < need:
                famine = 1
                self.state["res"]["food"] = 0
            else:
                self.state["res"]["food"] -= need
            self.state["turn"] += 1
            self.refresh(famine)
            if famine:
                events.append("EVENT turn=%d kind=famine need=%d" % (self.state["turn"], need))
            score = civ_score(self.reg.all(), self.state)
            if self.state["era"] < 3 and score >= (250 if self.state["era"] == 1 else 700):
                self.state["era"] += 1
                events.append(
                    "EVENT turn=%d kind=era era=%s"
                    % (self.state["turn"], ["stone", "bronze", "iron"][self.state["era"] - 1])
                )
        summary = "TICK turn=%d era=%s food=%d wood=%d stone=%d gold=%d population=%d happiness=%d score=%d" % (
            self.state["turn"],
            ["stone", "bronze", "iron"][self.state["era"] - 1],
            self.state["res"]["food"], self.state["res"]["wood"],
            self.state["res"]["stone"], self.state["res"]["gold"],
            population(self.reg.all()), self.state["happiness"],
            civ_score(self.reg.all(), self.state),
        )
        return [summary] + events
