"""Player entities, enum-like constants, validators, and metric formulas."""
from dataclasses import dataclass

from lexer import ProtocolError, ident, parse_int, reject_unknown, require

SPORTS = ("basketball", "football", "tennis", "running")
RESULTS = ("win", "loss", "draw")
METRICS = ("impact", "points", "assists", "minutes", "efficiency")


@dataclass
class Player:
    """A mutable roster member with cumulative statistics."""

    player_id: str
    name: str
    sport: str
    team: str
    rating: int
    games: int = 0
    wins: int = 0
    draws: int = 0
    points: int = 0
    assists: int = 0
    minutes: int = 0

    def copy(self):
        return Player(self.player_id, self.name, self.sport, self.team,
                      self.rating, self.games, self.wins, self.draws,
                      self.points, self.assists, self.minutes)

    def impact(self):
        return self.points * 2 + self.assists * 3 + self.wins * 5 + self.rating

    def efficiency(self):
        if self.minutes <= 0:
            return 0
        return (self.points + 2 * self.assists + 3 * self.wins) * 100 // self.minutes

    def metric(self, name):
        if name == "impact":
            return self.impact()
        if name == "efficiency":
            return self.efficiency()
        return getattr(self, name)


def parse_sport(fields):
    sport = fields["sport"]
    if sport not in SPORTS:
        raise ProtocolError("ARG", "sport=" + sport)
    return sport


def parse_register(fields):
    """Validate a complete profile and construct a zero-stat player."""
    require(fields, ("id", "name", "sport", "team", "rating"))
    reject_unknown(fields, ("id", "name", "sport", "team", "rating"))
    player_id = ident(fields["id"], "id", 16)
    name = ident(fields["name"], "name", 24)
    team = ident(fields["team"], "team", 24)
    rating = parse_int(fields["rating"], 1, 100, "rating")
    return Player(player_id, name, parse_sport(fields), team, rating)


def parse_record(fields):
    """Validate one match contribution and its result."""
    require(fields, ("id", "points", "assists", "minutes", "result"))
    reject_unknown(fields, ("id", "points", "assists", "minutes", "result"))
    result = fields["result"]
    if result not in RESULTS:
        raise ProtocolError("ARG", "result=" + result)
    return {
        "id": ident(fields["id"], "id", 16),
        "points": parse_int(fields["points"], 0, 200, "points"),
        "assists": parse_int(fields["assists"], 0, 100, "assists"),
        "minutes": parse_int(fields["minutes"], 1, 120, "minutes"),
        "result": result,
    }


def parse_update(fields):
    """Validate the optional profile fields present in an update."""
    require(fields, ("id",))
    reject_unknown(fields, ("id", "name", "team", "rating"))
    changes = {}
    if "name" in fields:
        changes["name"] = ident(fields["name"], "name", 24)
    if "team" in fields:
        changes["team"] = ident(fields["team"], "team", 24)
    if "rating" in fields:
        changes["rating"] = parse_int(fields["rating"], 1, 100, "rating")
    if not changes:
        raise ProtocolError("ARG", "missing=field")
    return ident(fields["id"], "id", 16), changes
