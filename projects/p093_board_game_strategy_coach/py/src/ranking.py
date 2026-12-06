"""Deterministic multi-key ranking, tie-breaking and top-K views."""

from store import score_of, ACTIONS
from query import numeric_key

ACTION_ORDER = sorted(ACTIONS)


def rank_key(player):
    """Score descending, then vp descending, then numeric id ascending."""
    return (-score_of(player), -player.vp, numeric_key(player))


def ranked_players(game):
    """Full ranking of every player in the match."""
    return sorted(game.players, key=rank_key)


def top_k(game, k):
    """First k entries of the ranking, clamped to the player count."""
    if k <= 0:
        return []
    return ranked_players(game)[:k]


def worst_player(game):
    """Lowest ranked player, used by the coaching advice footer."""
    if not game.players:
        return None
    return ranked_players(game)[-1]


def cmd_state(game, tokens):
    """STATE — print the ranking table in a stable order."""
    if not game.ready:
        return ["ERR NO_INIT"]
    ordered = ranked_players(game)
    lines = ["STATE " + str(len(ordered))]
    for index, player in enumerate(ordered):
        lines.append("RANK %d %s %d" % (index + 1, player.pid, score_of(player)))
    return lines


def spread(game):
    """Score gap between the leader and the trailing player."""
    if not game.players:
        return 0
    ordered = ranked_players(game)
    return score_of(ordered[0]) - score_of(ordered[-1])
