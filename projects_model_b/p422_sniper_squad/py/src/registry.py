"""Indexed repositories for snipers, missions and mutable squad budget."""

import copy


class Registry:
    def __init__(self):
        self.initialized = False
        self.budget = 0
        self.snipers = {}
        self.missions = {}

    def reset(self, budget):
        self.initialized = True
        self.budget = budget
        self.snipers = {}
        self.missions = {}

    def add_sniper(self, sniper):
        self.snipers[sniper["id"]] = sniper

    def add_mission(self, mission):
        self.missions[mission["id"]] = mission

    def sniper(self, ident):
        return self.snipers.get(ident)

    def mission(self, ident):
        return self.missions.get(ident)

    def snapshot(self):
        return copy.deepcopy(
            {
                "initialized": self.initialized,
                "budget": self.budget,
                "snipers": self.snipers,
                "missions": self.missions,
            }
        )

    def restore(self, state):
        self.initialized = state["initialized"]
        self.budget = state["budget"]
        self.snipers = copy.deepcopy(state["snipers"])
        self.missions = copy.deepcopy(state["missions"])

    def tally(self):
        cleared = sum(1 for m in self.missions.values() if m["status"] == "CLEARED")
        failed = sum(1 for m in self.missions.values() if m["status"] == "FAILED")
        return cleared, failed
