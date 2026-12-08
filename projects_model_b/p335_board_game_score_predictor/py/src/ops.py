"""Stateful registration, recording, and prediction policies."""

from domain import DEFENSIVE, STRATEGY_ORDER, apply_score, projection


def op_register(registry, journal, player_id, game_code, skill_bp, strategy):
    """Create a profile, snapshot the action, and return its protocol line."""
    if registry.has(player_id):
        return "ERR DUP"
    if strategy not in STRATEGY_ORDER:
        return "ERR ARG"
    player = registry.add(player_id, game_code, skill_bp, strategy)
    if player is None:
        return "ERR DUP"
    journal.record_register(player_id)
    return "OK REGISTER {} {}".format(player_id, game_code)


def op_record(registry, journal, player_id, score, table_size):
    """Apply one match observation after all policy checks succeed."""
    player = registry.find(player_id)
    if player is None:
        return "ERR NOTFOUND"
    old_matches = player.matches
    old_total = player.total
    old_best = player.best
    old_last = player.last
    if not apply_score(player, score, table_size):
        return "ERR RANGE"
    registry.append_score(player.game_code, score)
    journal.record_score(player.player_id, player.game_code, score,
                        old_matches, old_total, old_best, old_last)
    average = player.total // player.matches
    return "OK RECORD {} {} matches={} avg={}".format(
        player.player_id, score, player.matches, average)


def op_predict(registry, player_id, table_size):
    """Produce a projection without mutating history."""
    player = registry.find(player_id)
    if player is None:
        return "ERR NOTFOUND"
    if table_size < 2 or table_size > 8:
        return "ERR RANGE"
    score = projection(player, table_size)
    return "PREDICT {} {} {}".format(player_id, player.game_code, score)


def record_snapshot_ok(player):
    """Small guard used by record policy checks."""
    return player.matches >= 0 and player.total >= 0 and player.best >= 0


def strategy_is_defensive(strategy):
    """Keep the defensive path explicit for policy branches."""
    return strategy == DEFENSIVE
