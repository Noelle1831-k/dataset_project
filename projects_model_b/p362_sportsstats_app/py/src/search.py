"""Predicate filtering, range scans, ranking, and top-K selection."""
from domain import METRICS, SPORTS, Player
from lexer import ProtocolError, ident, parse_int, reject_unknown, require


def parse_leaderboard(fields):
    require(fields, ("metric", "top"))
    reject_unknown(fields, ("metric", "top", "sport", "min_games"))
    metric = fields["metric"]
    if metric not in METRICS:
        raise ProtocolError("ARG", "metric=" + metric)
    top = parse_int(fields["top"], 1, 50, "top")
    sport = None
    if "sport" in fields:
        sport = fields["sport"]
        if sport not in SPORTS:
            raise ProtocolError("ARG", "sport=" + sport)
    min_games = 0
    if "min_games" in fields:
        min_games = parse_int(fields["min_games"], 0, 1000, "min_games")
    return metric, top, sport, min_games


def parse_report(fields):
    if "id" in fields:
        reject_unknown(fields, ("id",))
        return {"kind": "player", "id": ident(fields["id"], "id", 16)}
    require(fields, ("scope",))
    reject_unknown(fields, ("scope", "sport", "min_games"))
    if fields["scope"] != "summary":
        raise ProtocolError("ARG", "scope=" + fields["scope"])
    sport = None
    if "sport" in fields:
        sport = fields["sport"]
        if sport not in SPORTS:
            raise ProtocolError("ARG", "sport=" + sport)
    min_games = 0
    if "min_games" in fields:
        min_games = parse_int(fields["min_games"], 0, 1000, "min_games")
    return {"kind": "summary", "sport": sport, "min_games": min_games}


def filter_players(registry, sport=None, min_games=0):
    selected = []
    for player in registry.players():
        if sport is not None and player.sport != sport:
            continue
        if player.games < min_games:
            continue
        selected.append(player)
    return selected


def rank_players(players, metric_name, top):
    ordered = sorted(players, key=lambda p: (-p.metric(metric_name), p.player_id))
    return ordered[:top]
