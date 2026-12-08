"""Integer statistical rollups and stable output formatters."""
import domain, search


def mean(values):
    """Floor mean of a non-empty integer sample."""
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median(values):
    """Lower-middle median for an even-sized integer sample."""
    ordered = sorted(values)
    size = len(ordered)
    mid = size // 2
    if size % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def percentile(values, pct):
    """Nearest-rank percentile using integer index arithmetic."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (pct * len(ordered) + 99) // 100
    index = rank - 1
    if index < 0:
        index = 0
    if index >= len(ordered):
        index = len(ordered) - 1
    return ordered[index]


def outlier_count(values):
    """Count samples outside the broad [mean/2, mean*2] guard band."""
    if not values:
        return 0
    center = mean(values)
    low = center // 2
    high = center * 2
    count = 0
    for value in values:
        if value < low or value > high:
            count += 1
    return count


def holder_count(registry, team):
    """Count currently held objective zones for one side."""
    total = 0
    for zone in registry.zones.values():
        if zone["holder"] == team:
            total += 1
    return total


def team_score(registry, team):
    """Combined combat, survival and objective score."""
    roster = registry.team_units(team)
    active = 0
    total_damage = 0
    kills = 0
    for unit in roster:
        total_damage += unit.damage
        kills += unit.kills
        if unit.status == domain.STATUS_ACTIVE:
            active += 1
    return (active * 100 + kills * 50 + holder_count(registry, team) * 300
            + total_damage // 10)


def format_unit(unit):
    """Render one canonical unit record."""
    return ("UNIT id=%s team=%s weapon=%s hp=%d/%d armor=%d damage=%d "
            "kills=%d status=%s zone=%s" % (unit.callsign, unit.team,
            unit.weapon, unit.hp, unit.max_hp, unit.armor, unit.damage,
            unit.kills, unit.status, unit.last_zone))


def format_team(registry, team):
    """Render a complete team rollup."""
    roster = registry.team_units(team)
    hp = 0
    max_hp = 0
    damage = 0
    kills = 0
    active = 0
    for unit in roster:
        hp += unit.hp
        max_hp += unit.max_hp
        damage += unit.damage
        kills += unit.kills
        if unit.status == domain.STATUS_ACTIVE:
            active += 1
    return ("TEAM name=%s units=%d active=%d hp=%d/%d damage=%d kills=%d "
            "zones=%d score=%d" % (team, len(roster), active, hp, max_hp,
            damage, kills, holder_count(registry, team),
            team_score(registry, team)))


def summary_line(registry):
    """Render a statistical summary independent of leaderboard order."""
    roster = registry.all_units()
    if not roster:
        return ("SUMMARY count=0 damage=0 kills=0 hp_mean=0 hp_median=0 "
                "hp_p90=0 outliers=0 history=0")
    hp_values = [unit.hp for unit in roster]
    damage = sum(unit.damage for unit in roster)
    kills = sum(unit.kills for unit in roster)
    return ("SUMMARY count=%d damage=%d kills=%d hp_mean=%d hp_median=%d "
            "hp_p90=%d outliers=%d history=%d" % (len(roster), damage, kills,
            mean(hp_values), median(hp_values), percentile(hp_values, 90),
            outlier_count(hp_values), len(registry.units)))


def report_lines(registry, metric, limit):
    """Build ranked leaderboard records followed by one summary."""
    ranked = search.rank_units(registry.all_units(), metric, limit)
    lines = []
    for position, unit in enumerate(ranked, 1):
        lines.append("RANK n=%d id=%s team=%s metric=%s value=%d" %
                     (position, unit.callsign, unit.team, metric,
                      search.metric_value(unit, metric)))
    lines.append(summary_line(registry))
    return lines
