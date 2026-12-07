"""State-mutating transitions for players, tiers, rolls and purchases."""

import parser
import store
import history


def cmd_tier(game, hist, args):
    """Append one tower tier, honoring the capacity limit."""
    if len(args) != 1:
        return parser.ERR_ARGS
    value = parser.require_range(args[0], 1, 9)
    if value is None:
        return parser.ERR_NUM
    if len(game.tiers) >= store.MAX_TIERS:
        return "ERR CAP"
    hist.push(game)
    count = game.add_tier(value)
    return "OK TIER %d %d" % (value, count)


def cmd_add(game, hist, args):
    """Register a new player with zeroed counters."""
    if len(args) != 2:
        return parser.ERR_ARGS
    pid = parser.require_range(args[0], 1, 100000)
    if pid is None:
        return parser.ERR_NUM
    name = parser.parse_name(args[1])
    if name is None:
        return parser.ERR_ARGS
    if game.has_player(pid):
        return "ERR DUP"
    if not game.capacity_ok():
        return "ERR CAP"
    hist.push(game)
    game.add_player(pid, name)
    return "OK ADD %d %s" % (pid, name)


def cmd_roll(game, hist, args):
    """Roll two dice through the tower and bank the result."""
    if len(args) != 1:
        return parser.ERR_ARGS
    pid = parser.require_range(args[0], 1, 100000)
    if pid is None:
        return parser.ERR_NUM
    player = game.get_player(pid)
    if player is None:
        return parser.ERR_NOT_FOUND
    hist.push(game)
    d1 = game.next_die()
    d2 = game.next_die()
    tiers = game.tier_sum()
    gain = d1 + d2 + tiers
    player.score += gain
    player.rolls += 1
    player.tokens += len(game.tiers)
    game.record_roll(store.RollRecord(pid, d1, d2, gain))
    return "OK ROLL %d %d %d %d" % (pid, d1, d2, gain)


def cmd_step(game, hist, args):
    """Spend tokens on a tower-assisted bonus re-roll."""
    if len(args) != 2:
        return parser.ERR_ARGS
    pid = parser.require_range(args[0], 1, 100000)
    spent = parser.require_range(args[1], 1, 1000)
    if pid is None or spent is None:
        return parser.ERR_NUM
    player = game.get_player(pid)
    if player is None:
        return parser.ERR_NOT_FOUND
    if len(game.tiers) < 1:
        return "ERR NOTOWER"
    if player.tokens < spent:
        return "ERR FUNDS"
    hist.push(game)
    gain = spent // 100 + len(game.tiers)
    player.tokens -= spent
    player.score += gain
    player.rolls += 1
    return "OK STEP %d %d %d %d" % (pid, spent, gain, player.score)


def total_score(players):
    """Sum every player's score with a plain accumulator."""
    total = 0
    for player in players:
        total += player.score
    return total
