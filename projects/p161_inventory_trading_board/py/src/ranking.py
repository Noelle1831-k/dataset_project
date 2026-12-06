"""Seller leaderboard with explicit integer tie-breaking."""

from parser import bounded


def rank_order(player):
    """Create an ascending sort tuple whose numeric fields are negated."""
    return (-player.revenue, -player.avg_x100(),
            -player.trades, player.pid)


def rank_sellers(board, args):
    if len(args) != 1:
        return "ERR ARG"
    limit = bounded(args[0], 0, 1000000000)
    if limit is None:
        return "ERR ARG"
    sellers = []
    for player in board.players.values():
        if player.revenue > 0:
            sellers.append(player)
    sellers.sort(key=rank_order)
    shown = min(limit, len(sellers))
    lines = ["RANK %d" % shown]
    pos = 0
    while pos < shown:
        player = sellers[pos]
        lines.append("%d %s %d %d %d" % (
            pos + 1, player.pid, player.revenue,
            player.trades, player.avg_x100()))
        pos += 1
    return "\n".join(lines)
