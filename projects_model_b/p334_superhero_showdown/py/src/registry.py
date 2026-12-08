"""Insertion-ordered repository for heroes and villains plus counters."""


class Registry:
    """Two indexed maps that preserve registration order for stable scans."""

    def __init__(self):
        self.hero_map = {}
        self.villain_map = {}
        self.hero_order = []
        self.villain_order = []

    def add_hero(self, hero):
        """Store a hero and remember its registration slot."""
        self.hero_map[hero.hid] = hero
        self.hero_order.append(hero.hid)

    def add_villain(self, villain):
        """Store a villain and remember its registration slot."""
        self.villain_map[villain.vid] = villain
        self.villain_order.append(villain.vid)

    def hero(self, hid):
        return self.hero_map.get(hid)

    def villain(self, vid):
        return self.villain_map.get(vid)

    def hero_count(self):
        return len(self.hero_order)

    def villain_count(self):
        return len(self.villain_order)

    def all_heroes(self):
        """Return heroes in registration order, never in hash order."""
        return [self.hero_map[hid] for hid in self.hero_order]

    def all_villains(self):
        return [self.villain_map[vid] for vid in self.villain_order]

    def defeated_count(self):
        """Count villains whose hp pool is exhausted."""
        total = 0
        for villain in self.all_villains():
            if villain.defeated():
                total += 1
        return total
