"""Integer statistical rollups and canonical output formatters."""
from domain import Player


def percentile(values, percent):
    if not values:
        return 0
    ordered = sorted(values)
    index = (len(ordered) - 1) * percent // 100
    return ordered[index]


def summarize(players):
    count = len(players)
    if count == 0:
        return None
    total_impact = sum(player.impact() for player in players)
    points = [player.points for player in players]
    impacts = [player.impact() for player in players]
    leader = sorted(players, key=lambda p: (-p.impact(), p.player_id))[0]
    return {
        "count": count,
        "mean_impact": total_impact // count,
        "median_points": percentile(points, 50),
        "p90_impact": percentile(impacts, 90),
        "leader": leader,
    }


def render_player(player):
    return ("PLAYER id={} name={} sport={} team={} rating={} games={} wins={} "
            "draws={} points={} assists={} minutes={} impact={} efficiency={}").format(
                player.player_id, player.name, player.sport, player.team, player.rating,
                player.games, player.wins, player.draws, player.points, player.assists,
                player.minutes, player.impact(), player.efficiency())


def render_ranking(rows, metric_name):
    lines = []
    rank = 1
    for player in rows:
        lines.append("rank={} id={} name={} team={} value={}".format(
            rank, player.player_id, player.name, player.team,
            player.metric(metric_name)))
        rank += 1
    return lines


def render_summary(data):
    if data is None:
        return []
    leader = data["leader"]
    return [
        "SUMMARY count={}".format(data["count"]),
        "MEAN_IMPACT value={}".format(data["mean_impact"]),
        "MEDIAN_POINTS value={}".format(data["median_points"]),
        "P90_IMPACT value={}".format(data["p90_impact"]),
        "TOP id={} value={}".format(leader.player_id, leader.impact()),
        "END",
    ]
