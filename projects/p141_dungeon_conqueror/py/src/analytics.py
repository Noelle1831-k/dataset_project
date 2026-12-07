"""Aggregate dungeon statistics and integer report formatting."""

from store import count_alive, sorted_entities
from ranking import threat_score


def median_of(values):
    """Compute a floor median for a sorted or unsorted integer list."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def run_stats(game):
    """Build the STATE and STATS report in a stable field order."""
    if not game.inited:
        return ["ERR NO_INIT"]
    monsters = sorted_entities(game, "M", True)
    treasures = count_alive(game, "T")
    total_hp = 0
    total_atk = 0
    threat_total = 0
    scores = []
    hps = []
    for monster in monsters:
        total_hp += monster.hp
        total_atk += monster.atk
        score = threat_score(monster)
        threat_total += score
        scores.append(score)
        hps.append(monster.hp)
    average_hp = total_hp // len(monsters) if monsters else 0
    maximum_threat = max(scores) if scores else 0
    state_line = (
        "STATE turn=%d hero_hp=%d hero_max=%d atk=%d px=%d py=%d gold=%d kills=%d"
        % (game.turns, game.hero_hp, game.hero_max, game.hero_atk,
           game.pos_x, game.pos_y, game.gold, game.kills)
    )
    stats_line = (
        "STATS monsters=%d treasures=%d total_hp=%d total_atk=%d threat=%d "
        "avg_hp=%d median_hp=%d max_threat=%d"
        % (len(monsters), treasures, total_hp, total_atk, threat_total,
           average_hp, median_of(hps), maximum_threat)
    )
    return [state_line, stats_line, "END STATS"]
