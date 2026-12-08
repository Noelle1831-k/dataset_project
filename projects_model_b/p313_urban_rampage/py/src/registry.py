"""Indexed vigilante repository with snapshot and aggregate helpers."""

from domain import Campaign, Vigilante


class Registry:
    """Insertion-ordered entity store bound to one campaign."""

    def __init__(self):
        self.campaign = None
        self.entities = {}
        self.order = []

    def bind(self, campaign):
        """Attach the campaign created by INIT."""
        self.campaign = campaign

    def ready(self):
        """True once INIT has succeeded."""
        return self.campaign is not None and self.campaign.initialized

    def add(self, vig):
        """Insert a new vigilante, rejecting duplicate identifiers."""
        if vig.vid in self.entities:
            return False
        self.entities[vig.vid] = vig
        self.order.append(vig.vid)
        return True

    def has(self, vid):
        """Membership check used by duplicate guards."""
        return vid in self.entities

    def get(self, vid):
        """Lookup returning None for missing identifiers."""
        return self.entities.get(vid)

    def all(self):
        """All entities in recruitment order."""
        return [self.entities[vid] for vid in self.order]

    def count(self):
        """Number of registered vigilantes."""
        return len(self.order)

    def total_score(self):
        """Aggregate score across the roster."""
        total = 0
        for vig in self.all():
            total += vig.score
        return total

    def total_captures(self):
        """Aggregate captures across the roster."""
        total = 0
        for vig in self.all():
            total += vig.captures
        return total

    def total_heat(self):
        """Aggregate heat across the roster."""
        total = 0
        for vig in self.all():
            total += vig.heat
        return total

    def snapshot(self):
        """Deep copy of campaign plus entities for journal replay."""
        camp = None
        if self.campaign is not None:
            camp = Campaign(
                districts=self.campaign.districts,
                budget=self.campaign.budget,
                turn=self.campaign.turn,
                initialized=self.campaign.initialized,
            )
        copies = {}
        for vid in self.order:
            src = self.entities[vid]
            copies[vid] = Vigilante(
                vid=src.vid,
                skill=src.skill,
                stealth=src.stealth,
                weapon=src.weapon,
                score=src.score,
                captures=src.captures,
                deployments=src.deployments,
                heat=src.heat,
            )
        return {"campaign": camp, "entities": copies, "order": list(self.order)}

    def restore(self, snap):
        """Replace live state from a journal snapshot."""
        self.campaign = snap["campaign"]
        self.entities = snap["entities"]
        self.order = snap["order"]
