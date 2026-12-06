"""Filtering, listing and predicate matching over the enemy roster."""

from parser import CmdError, KINDS, parse_int, require_arity
from ranking import rank_enemies


def matches(enemy, kind):
    """Predicate: ALL keeps everything, otherwise exact kind equality."""
    if kind == "ALL":
        return True
    return enemy.kind == kind


def filter_enemies(state, kind):
    """Scan the roster and collect units satisfying the predicate."""
    found = []
    for enemy in state.enemies:
        if matches(enemy, kind):
            found.append(enemy)
    return found


def cmd_list(state, args):
    if not state.initialized:
        raise CmdError("NO_INIT")
    require_arity(args, 2)
    kind = args[0]
    if kind != "ALL" and kind not in KINDS:
        raise CmdError("KIND")
    limit = parse_int(args[1], 0, 1000, "LIMIT")
    ordered = rank_enemies(filter_enemies(state, kind))
    stop = len(ordered) if limit == 0 else min(limit, len(ordered))
    lines = ["LIST count=%d" % stop]
    for enemy in ordered[:stop]:
        lines.append(
            "ENEMY id=%s kind=%s hp=%d bounty=%d dist=%d speed=%d"
            % (enemy.eid, enemy.kind, enemy.hp, enemy.bounty, enemy.dist, enemy.speed)
        )
    return lines
