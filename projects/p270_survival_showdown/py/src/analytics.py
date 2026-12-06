"""Integer-only aggregate statistics for the survival engine."""

from mutations import guard_init
from parser import require_arity
from ranking import top_bounty, top_ids


def total_hp(items):
    total = 0
    for enemy in items:
        total += enemy.hp
    return total


def mean_hp(items):
    if len(items) == 0:
        return 0
    return total_hp(items) // len(items)


def median_hp(items):
    """Median with the lower middle element on even counts."""
    if len(items) == 0:
        return 0
    values = sorted(enemy.hp for enemy in items)
    return values[(len(values) - 1) // 2]


def cmd_stats(state, args):
    guard_init(state)
    require_arity(args, 0)
    items = state.enemies
    alive = 1 if state.alive else 0
    line = (
        "STATS tick=%d arena=%d enemies=%d alive=%d hp=%d ammo=%d score=%d "
        "kills=%d best_combo=%d total_hp=%d total_bounty=%d mean_hp=%d "
        "median_hp=%d top_bounty=%d top=%s"
        % (
            state.tick,
            state.arena,
            len(items),
            alive,
            state.hp,
            state.ammo,
            state.score,
            state.kills,
            state.best_combo,
            total_hp(items),
            sum(enemy.bounty for enemy in items),
            mean_hp(items),
            median_hp(items),
            top_bounty(items),
            top_ids(items, 3),
        )
    )
    return [line]
