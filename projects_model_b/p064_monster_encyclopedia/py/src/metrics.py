"""Statistical rollups and the final aggregate report formatter."""
from domain import tier_for


def lower_median(values):
    """Return the lower median so even counts avoid any rounding decision."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def percentile(values, percent):
    """Nearest-lower percentile using non-negative integer indexing."""
    if not values:
        return 0
    ordered = sorted(values)
    index = ((len(ordered) - 1) * percent) // 100
    return ordered[index]


def report(reg):
    """Build the canonical aggregate line from current registry state."""
    hp_values = [m.hp for m in reg.monsters.values()]
    rewards = [m.reward for m in reg.monsters.values()]
    total_reward = reg.reward_total
    defeated = reg.defeated_count()
    bosses = sum(1 for m in reg.monsters.values() if tier_for(m.reward) == "boss")
    count = len(reg.monsters)
    average = total_reward // count if count else 0
    return ("REPORT monsters=%d defeated=%d reward_total=%d bosses=%d "
            "avg_reward=%d avg_hp=%d median_hp=%d p90_hp=%d max_reward=%d"
            % (count, defeated, total_reward, bosses, average,
               sum(hp_values) // count if count else 0,
               lower_median(hp_values), percentile(hp_values, 90),
               max(rewards) if rewards else 0))
