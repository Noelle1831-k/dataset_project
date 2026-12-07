"""Predicate filtering, multi-key ordering and bounded leaderboards."""

from domain import ALIVE, DOWN, TEAMS, WEAPONS
from lexer import ParseError, as_choice, as_int, ensure_opts


def render_player(player):
    """Canonical one-line roster representation shared by list commands."""
    return (
        "id={} name={} team={} weapon={} hp={} atk={} armor={} "
        "status={} score={} kills={} credits={}"
    ).format(
        player.id, player.name, player.team, player.weapon, player.hp,
        player.atk, player.armor, player.status, player.score, player.kills,
        player.credits
    )


def _optional_int(opts, key, low, high, default):
    if key not in opts:
        return default
    return as_int(opts, key, low, high)


def _score_key(player):
    return (-player.score, -player.kills, player.id)


class SearchEngine:
    """Read-only query facade over the live registry."""

    def __init__(self, registry):
        self.registry = registry

    def filtered(self, opts):
        """Apply exact-match, inclusive score and bounded-result predicates."""
        ensure_opts(
            opts,
            ("team", "weapon", "status", "min_score", "max_score", "sort", "limit"),
        )
        team = as_choice(opts, "team", TEAMS, required=False)
        weapon = as_choice(opts, "weapon", tuple(WEAPONS), required=False)
        status = as_choice(opts, "status", (ALIVE, DOWN), required=False)
        minimum = _optional_int(opts, "min_score", 0, 999999, 0)
        maximum = _optional_int(opts, "max_score", 0, 999999, 999999)
        mode = as_choice(opts, "sort", ("score", "id", "name"), required=False) or "score"
        limit = _optional_int(opts, "limit", 1, 48, 48)
        if minimum > maximum:
            raise ParseError("RANGE")
        rows = []
        for player in self.registry.all_players():
            if team is not None and player.team != team:
                continue
            if weapon is not None and player.weapon != weapon:
                continue
            if status is not None and player.status != status:
                continue
            if player.score < minimum or player.score > maximum:
                continue
            rows.append(player)
        if mode == "score":
            rows.sort(key=_score_key)
        elif mode == "id":
            rows.sort(key=lambda item: item.id)
        else:
            rows.sort(key=lambda item: (item.name, item.id))
        rows = rows[:limit]
        return ["FILTER count={}".format(len(rows))] + [render_player(row) for row in rows]

    def leaderboard(self, opts):
        """Rank by score, kills and id with a stable top-K cutoff."""
        ensure_opts(opts, ("k", "team"))
        team = as_choice(opts, "team", TEAMS, required=False)
        k = _optional_int(opts, "k", 1, 20, 5)
        rows = [player for player in self.registry.all_players() if team is None or player.team == team]
        rows.sort(key=_score_key)
        rows = rows[:k]
        lines = ["LEADERBOARD count={}".format(len(rows))]
        for rank, player in enumerate(rows, 1):
            lines.append(
                "rank={} id={} name={} team={} score={} kills={} status={}".format(
                    rank, player.id, player.name, player.team, player.score,
                    player.kills, player.status
                )
            )
        return lines
