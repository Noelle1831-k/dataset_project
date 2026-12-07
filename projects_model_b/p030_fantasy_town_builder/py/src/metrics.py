"""Exact integer statistical rollups and canonical output formatters."""

import domain


class MetricsCalculator:
    """Render town state, inspection rows, and aggregate statistics."""

    def __init__(self, registry):
        self.registry = registry

    def summary(self, state):
        """Emit one canonical summary line for the current town."""
        score = domain.prosperity(state, self.registry.items())
        return ("SUMMARY tick=%d buildings=%d gold=%d mana=%d wood=%d pop=%d happy=%d prosperity=%d"
                % (state["tick"], self.registry.count(), state["gold"], state["mana"],
                   state["wood"], state["population"], state["happiness"], score))

    def inspect(self, building):
        """Render one building's settled attributes and investment."""
        return ("BUILDING id=%s type=%s tier=%d x=%d y=%d value=%d upkeep_gold=%d"
                " upkeep_mana=%d invested_gold=%d"
                % (building["id"], building["type"], building["tier"], building["x"],
                   building["y"], domain.building_value(building),
                   domain.building_upkeep(building)[0],
                   domain.building_upkeep(building)[1], building["invested_gold"]))

    def list_row(self, position, building):
        """Render a ranked filter row."""
        return ("ROW rank=%d id=%s type=%s tier=%d value=%d x=%d y=%d"
                % (position, building["id"], building["type"], building["tier"],
                   domain.building_value(building), building["x"], building["y"]))

    def rank_row(self, position, building):
        """Render a leaderboard row."""
        return ("RANK pos=%d id=%s value=%d tier=%d type=%s"
                % (position, building["id"], domain.building_value(building),
                   building["tier"], building["type"]))

    def statistics(self, items):
        """Compute count, total, mean, median, p90, minimum, and maximum."""
        values = sorted(domain.building_value(item) for item in items)
        count = len(values)
        if count == 0:
            return "STATS n=0 total=0 mean_x100=0 median=0 p90=0 min=0 max=0"
        total = sum(values)
        mean_x100 = total * 100 // count
        median = values[count // 2]
        if count % 2 == 0:
            median = (values[count // 2 - 1] + values[count // 2]) // 2
        p90 = values[(count - 1) * 90 // 100]
        return ("STATS n=%d total=%d mean_x100=%d median=%d p90=%d min=%d max=%d"
                % (count, total, mean_x100, median, p90, values[0], values[-1]))
