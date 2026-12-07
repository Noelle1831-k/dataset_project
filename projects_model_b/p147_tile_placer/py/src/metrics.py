"""Integer statistical rollups and canonical protocol formatters."""

from domain import tile_text


class MetricsCalculator:
    """Compute exact integer summaries over a registry snapshot."""

    def __init__(self, registry):
        self.registry = registry

    def scores(self):
        """Return player scores in stable identifier order."""
        return [self.registry.player(pid).score for pid in range(1, self.registry.player_count + 1)]

    def median(self, values):
        """Use non-negative integer midpoint for an even-sized sample."""
        ordered = sorted(values)
        size = len(ordered)
        if size == 0:
            return 0
        middle = size // 2
        if size % 2 == 1:
            return ordered[middle]
        return (ordered[middle - 1] + ordered[middle]) // 2

    def summary(self):
        """Aggregate totals, central score, best placement and tile mix."""
        values = self.scores()
        total = sum(values)
        players = len(values)
        mean = total // players if players else 0
        placement_points = [cell.points for cell in self.registry.cells.values()]
        best = max(placement_points) if placement_points else 0
        return {
            "total": total,
            "mean": mean,
            "median": self.median(values),
            "best": best,
            "tiles": tile_text(self.registry.tile_counts),
        }

    def player_tiles(self, pid):
        """Format one player's owned tile mix."""
        state = self.registry.player(pid)
        return tile_text(state.tiles) if state is not None else "NONE"

    def render_metrics(self):
        """Render the aggregate METRICS protocol line."""
        summary = self.summary()
        return (
            f"METRICS total={summary['total']} mean={summary['mean']} "
            f"median={summary['median']} best={summary['best']} "
            f"tiles={summary['tiles']}"
        )


def format_board_header(registry):
    """Render stable board-level counters."""
    return (
        f"BOARD rows={registry.rows} cols={registry.cols} filled={registry.filled()} "
        f"placements={registry.placements} removals={registry.removals} "
        f"rollbacks={registry.rollbacks} turn={registry.turn} target={registry.target}"
    )


def format_player(registry, metrics, pid):
    """Render one player detail row with aggregate context."""
    state = registry.player(pid)
    return (
        f"PLAYER id={state.pid} score={state.score} placements={state.placements} "
        f"best={state.best} tiles={metrics.player_tiles(pid)}"
    )
