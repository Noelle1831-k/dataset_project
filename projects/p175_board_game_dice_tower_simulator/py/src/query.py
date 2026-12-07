"""Read-only filtering, range scans and state reporting."""

import parser


def cmd_query(game, args):
    """Look up one player and print the full record."""
    if len(args) != 1:
        return parser.ERR_ARGS
    pid = parser.require_range(args[0], 1, 100000)
    if pid is None:
        return parser.ERR_NUM
    player = game.get_player(pid)
    if player is None:
        return parser.ERR_NOT_FOUND
    return "OK QUERY %d %s %d %d %d" % (
        player.pid, player.name, player.tokens, player.score, player.rolls)


def filter_by_score(players, minimum):
    """Range scan: keep players whose score is at least `minimum`."""
    selected = []
    for player in players:
        if player.score < minimum:
            continue
        selected.append(player)
    return selected


def tier_report(game):
    """Render the tier line(s) for the STATE command."""
    if not game.tiers:
        return None
    parts = ["TIERS"]
    for value in game.tiers:
        parts.append(str(value))
    return " ".join(parts)


def report_state(game, hist):
    """Compose the STATE summary plus an optional tier detail line."""
    head = "OK STATE %d %d %d %d %d" % (
        game.seed, len(game.tiers), len(game.players),
        len(game.rolls), hist.depth())
    detail = tier_report(game)
    if detail is None:
        return head
    return head + "\n" + detail
