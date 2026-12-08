"""Integer statistical rollups and canonical report formatters."""


def mean_score(players):
    if not players:
        return 0
    total = 0
    for player in players:
        total += player.score
    return total // len(players)


def median_score(players):
    if not players:
        return 0
    scores = sorted(player.score for player in players)
    middle = len(scores) // 2
    if len(scores) % 2:
        return scores[middle]
    return (scores[middle - 1] + scores[middle]) // 2


def nearest_rank(values, numerator, denominator):
    """Nearest-rank percentile using integer ceiling arithmetic only."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (len(ordered) * numerator + denominator - 1) // denominator
    if rank < 1:
        rank = 1
    return ordered[rank - 1]


class MetricsCalculator:
    """Compute non-negative aggregate measures for a fighter snapshot."""

    def __init__(self, players):
        self.players = list(players)

    def mean(self):
        return mean_score(self.players)

    def median(self):
        return median_score(self.players)

    def p90(self):
        return nearest_rank([p.score for p in self.players], 9, 10)

    def top_score(self):
        if not self.players:
            return 0
        return max(p.score for p in self.players)


def render_player(player):
    """Render one complete entity record."""
    return ("REPORT id=%s role=%s hp=%d max=%d atk=%d def=%d item=%s "
            "score=%d wins=%d losses=%d kos=%d"
            % (player.pid, player.role, player.hp, player.max_hp, player.atk,
               player.defn, player.item, player.score, player.wins,
               player.losses, player.kos))


def render_row(index, player):
    """Render a filter-table position with its one-based ordinal."""
    return ("ROW pos=%d id=%s role=%s hp=%d score=%d kos=%d item=%s"
            % (index, player.pid, player.role, player.hp, player.score,
               player.kos, player.item))


def render_rank(index, player):
    """Render a leaderboard position with combat counters."""
    return ("RANK rank=%d id=%s score=%d kos=%d wins=%d losses=%d"
            % (index, player.pid, player.score, player.kos, player.wins,
               player.losses))
