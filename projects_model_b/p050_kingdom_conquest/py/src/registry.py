"""Indexed kingdom repository: state ownership, annexation and counters."""

import domain


class Repository:
    """Holds the single mutable kingdom plus lookup and aggregate helpers."""

    def __init__(self):
        self.state = domain.State()

    def initialized(self):
        return self.state.inited

    def start(self, gold, food, wood, pop, land):
        self.state = domain.new_state(gold, food, wood, pop, land)

    def owns(self, tid):
        return tid in self.state.owned

    def annex(self, tid, extra_land=2):
        """Add a conquered province to the realm and expand cultivated land."""
        if tid not in self.state.owned:
            self.state.owned.append(tid)
        self.state.land += extra_land

    def troops(self):
        return domain.troop_total(self.state)

    def capacity(self):
        return domain.army_capacity(self.state)

    def building_count(self):
        s = self.state
        return s.farm + s.market + s.lumber + s.barracks

    def bump(self, counter, amount=1):
        setattr(self.state, counter, getattr(self.state, counter) + amount)

    def province_rows(self):
        """Return owned world rows ordered by province id."""
        rows = [domain.province(tid) for tid in self.state.owned]
        return [row for row in rows if row is not None]

    def summary(self):
        s = self.state
        return {
            "turn": s.turn, "gold": s.gold, "food": s.food, "wood": s.wood,
            "pop": s.pop, "land": s.land, "troops": self.troops(),
            "owned": len(s.owned), "score": domain.score(s),
        }
