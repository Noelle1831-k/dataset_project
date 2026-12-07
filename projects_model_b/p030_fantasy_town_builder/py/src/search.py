"""Predicate filtering, deterministic sorting, and top-K leaderboards."""

import domain


class SearchEngine:
    """Apply non-mutating queries over building collections."""

    def __init__(self, registry):
        self.registry = registry

    def filtered(self, kind, tier):
        """Select buildings by archetype and optional tier."""
        result = []
        for item in self.registry.items():
            if kind != "all" and item["type"] != kind:
                continue
            if tier != 0 and item["tier"] != tier:
                continue
            result.append(item)
        return result

    def ordered(self, items, sort_key, descending):
        """Sort with id as the final ascending tie-breaker."""
        result = sorted(items, key=lambda item: item["id"])
        if sort_key == "id":
            result = sorted(result, key=lambda item: item["id"], reverse=descending)
        elif sort_key == "tier":
            result = sorted(result, key=lambda item: item["tier"], reverse=descending)
        else:
            result = sorted(result, key=domain.building_value, reverse=descending)
        return result

    def leaderboard(self, limit):
        """Rank by market value, tier, then id without float keys."""
        result = sorted(self.registry.items(), key=lambda item: item["id"])
        result = sorted(result, key=domain.building_value, reverse=True)
        result = sorted(result, key=lambda item: item["tier"], reverse=True)
        return result[:limit]

    def top_value(self):
        """Return the largest market value, or zero for an empty town."""
        values = [domain.building_value(item) for item in self.registry.items()]
        return max(values) if values else 0
