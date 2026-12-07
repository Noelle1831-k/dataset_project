"""Statistical rollups and the canonical REPORT formatter."""

from registry import BookingRegistry
from search import active_rates, top_booking


class MetricsCalculator:
    """Build one deterministic report line from a hotel state."""

    @staticmethod
    def mean_rate(rates):
        """Integer floor mean of active nightly rates."""
        total = 0
        for value in rates:
            total += value
        return total // len(rates) if rates else 0

    @staticmethod
    def median_rate(rates):
        """Lower-middle integer median for even-sized rate samples."""
        ordered = sorted(rates)
        if not ordered:
            return 0
        middle = len(ordered) // 2
        if len(ordered) % 2 == 1:
            return ordered[middle]
        return (ordered[middle - 1] + ordered[middle]) // 2

    @staticmethod
    def report(state):
        """Format all operational counters in fixed protocol order."""
        if not state.initialized:
            return "ERR EMPTY"
        active = BookingRegistry(state.records).active()
        rates = active_rates(state.records)
        count = len(active)
        occupancy = count * 10000 // state.rooms
        return (f"REPORT cash={state.cash} day={state.day} "
                f"rating={state.rating} active={count} "
                f"completed={state.completed} cancelled={state.cancelled} "
                f"revenue={state.revenue} occupancy_bp={occupancy} "
                f"mean_rate={MetricsCalculator.mean_rate(rates)} "
                f"median_rate={MetricsCalculator.median_rate(rates)} "
                f"top={top_booking(state.records)}")
