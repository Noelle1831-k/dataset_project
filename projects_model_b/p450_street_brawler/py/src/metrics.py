"""Integer-only statistical rollups and canonical summary formatting."""


class MetricsCalculator:
    """Compute arena score statistics without floating point."""

    def __init__(self, fighters):
        self.fighters = list(fighters)

    def total_score(self):
        total = 0
        for fighter in self.fighters:
            total += fighter.score
        return total

    def mean_score(self):
        if not self.fighters:
            return 0
        return self.total_score() // len(self.fighters)

    def median_score(self):
        if not self.fighters:
            return 0
        scores = sorted(fighter.score for fighter in self.fighters)
        middle = len(scores) // 2
        if len(scores) % 2 == 1:
            return scores[middle]
        return (scores[middle - 1] + scores[middle]) // 2

    def max_score(self):
        if not self.fighters:
            return 0
        return max(fighter.score for fighter in self.fighters)

    def active_count(self):
        total = 0
        for fighter in self.fighters:
            if fighter.status == "active":
                total += 1
        return total

    def ko_count(self):
        return len(self.fighters) - self.active_count()


def summary_line(fighters):
    """Render the stable SUMMARY line shared by every language."""
    calc = MetricsCalculator(fighters)
    return (f"SUMMARY count={len(fighters)} active={calc.active_count()} "
            f"ko={calc.ko_count()} total_score={calc.total_score()} "
            f"mean_score={calc.mean_score()} median_score={calc.median_score()} "
            f"max_score={calc.max_score()}")
