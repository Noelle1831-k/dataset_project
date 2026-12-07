"""Aggregate race statistics with integer floor averages."""

from ranking import rank_vehicles


def collect_stats(race):
    vehicles = race.all_vehicles()
    count = len(vehicles)
    finished = 0
    total_progress = 0
    total_damage = 0
    total_fuel = 0
    for vehicle in vehicles:
        if vehicle.finished:
            finished += 1
        total_progress += vehicle.progress
        total_damage += vehicle.damage
        total_fuel += vehicle.fuel
    leader = "-"
    ordered = rank_vehicles(race)
    if ordered:
        leader = ordered[0].vid
    stats = {
        "count": count,
        "finished": finished,
        "leader": leader,
        "avg_progress": total_progress // count if count else 0,
        "avg_damage": total_damage // count if count else 0,
        "avg_fuel": total_fuel // count if count else 0,
        "clock": race.clock,
    }
    return stats


def format_stats(race):
    stats = collect_stats(race)
    return "STATS %d %d %s %d %d %d %d" % (
        stats["count"], stats["finished"], stats["leader"],
        stats["avg_progress"], stats["avg_damage"],
        stats["avg_fuel"], stats["clock"],
    )
