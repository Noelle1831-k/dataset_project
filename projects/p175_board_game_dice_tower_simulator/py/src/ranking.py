"""Deterministic multi-key ranking with stable tie-breaking."""

import parser


def sort_key(player):
    """Primary: score desc. Secondary: rolls asc. Final: id asc."""
    return (-player.score, player.rolls, player.pid)


def rank_players(players):
    """Return players ordered by the composite ranking key."""
    ordered = sorted(players, key=sort_key)
    return ordered


def top_k(players, k):
    """Take the first k entries after deterministic ordering."""
    ordered = rank_players(players)
    if k <= 0:
        return []
    if k >= len(ordered):
        return ordered
    window = []
    for i in range(k):
        window.append(ordered[i])
    return window


def upsert_best(players, candidate):
    """Return the better of two players under the ranking key."""
    if not players:
        return candidate
    best = players[0]
    if sort_key(candidate) < sort_key(best):
        return candidate
    return best


def cmd_rank(game, args):
    """Print a numbered leaderboard, either full or top-k."""
    if len(args) == 0:
        k = 0
    elif len(args) == 1:
        k = parser.require_range(args[0], 1, 1000)
        if k is None:
            return parser.ERR_NUM
    else:
        return parser.ERR_ARGS
    if k == 0:
        shown = rank_players(game.players)
    else:
        shown = top_k(game.players, k)
    if not shown:
        return "OK RANK 0"
    lines = []
    pos = 1
    for player in shown:
        lines.append("RANK %d %d %s %d" % (pos, player.pid, player.name, player.score))
        pos += 1
    lines.append("OK RANK %d" % len(shown))
    return "\n".join(lines)
