"""Integer statistical rollups and canonical result formatting."""

from lexer import Fault


class MetricsCalculator:
    """Compute fleet-wide totals without floating point arithmetic."""

    def __init__(self, repository):
        self.repo = repository

    def points(self):
        return [car.points for car in self.repo.cars()]

    def total(self):
        total = 0
        for value in self.points():
            total += value
        return total

    def mean(self):
        values = self.points()
        if not values:
            return 0
        return self.total() // len(values)

    def median(self):
        values = sorted(self.points())
        if not values:
            return 0
        middle = len(values) // 2
        if len(values) % 2 == 1:
            return values[middle]
        return (values[middle - 1] + values[middle]) // 2

    def summary_line(self):
        cars = self.repo.size()
        return ("SUMMARY cars=%d total=%d mean=%d median=%d races=%d"
                % (cars, self.total(), self.mean(), self.median(), self.repo.total_races()))


def format_summary(repository):
    """Build the single summary line appended to leaderboard output."""
    return MetricsCalculator(repository).summary_line()


def format_error(code):
    """Normalize any exception code into the protocol error shape."""
    if not code:
        code = "INTERNAL"
    return "ERR %s" % code
