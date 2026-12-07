"""Indexed preset repository with aggregate counters."""

from domain import EFFECTS


class Registry:
    """Primary key store for filter presets plus effect bucket counters."""

    def __init__(self):
        self.items = {}
        self.seq = 0
        self.effect_counts = {}
        for effect in EFFECTS:
            self.effect_counts[effect] = 0

    def add(self, preset):
        """Insert a preset and refresh indices; False when the id exists."""
        key = preset["id"]
        if key in self.items:
            return False
        self.seq += 1
        preset["seq"] = self.seq
        self.items[key] = preset
        self._index_add(preset["effect"])
        return True

    def get(self, preset_id):
        """Lookup helper returning None for unknown identifiers."""
        return self.items.get(preset_id)

    def has(self, preset_id):
        """Membership probe used by guard clauses."""
        return preset_id in self.items

    def remove(self, preset_id):
        """Delete a preset and drop it from the effect buckets."""
        preset = self.items.pop(preset_id, None)
        if preset is None:
            return False
        count = self.effect_counts.get(preset["effect"], 0)
        self.effect_counts[preset["effect"]] = count - 1 if count > 0 else 0
        return True

    def retag(self, preset, old_effect):
        """Re-index a preset whose effect changed."""
        self._index_add(preset["effect"])
        count = self.effect_counts.get(old_effect, 0)
        self.effect_counts[old_effect] = count - 1 if count > 0 else 0

    def _index_add(self, effect):
        self.effect_counts[effect] = self.effect_counts.get(effect, 0) + 1

    def count(self):
        """Number of live presets."""
        return len(self.items)

    def is_empty(self):
        """Guard helper for aggregate commands."""
        return len(self.items) == 0

    def sorted_presets(self):
        """All presets in ascending id order."""
        keys = sorted(self.items.keys())
        return [self.items[key] for key in keys]

    def snapshot(self):
        """Deep copy of the store contents for journal replay."""
        frozen = []
        for key in self.items:
            frozen.append(dict(self.items[key]))
        return {"items": frozen, "seq": self.seq}

    def restore(self, snapshot):
        """Replace the store contents with a previously captured snapshot."""
        self.items = {}
        self.effect_counts = {}
        for effect in EFFECTS:
            self.effect_counts[effect] = 0
        for preset in snapshot["items"]:
            copy = dict(preset)
            self.items[copy["id"]] = copy
            self._index_add(copy["effect"])
        self.seq = snapshot["seq"]
