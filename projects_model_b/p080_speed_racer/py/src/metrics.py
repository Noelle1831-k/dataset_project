"""Integer race simulation, career rollups, and canonical report formatting."""
from domain import TRACKS


def simulate(racer, track, weather):
    """Compute elapsed milliseconds using only non-negative integer arithmetic."""
    speed_w, accel_w, handling_w, length_m = TRACKS[track]
    speed, accel, handling = racer.effective()
    ability = speed * speed_w + accel * accel_w + handling * handling_w
    if weather == "RAIN":
        ability -= max(0, 80 - handling) * 3
    elif weather == "FOG":
        ability -= max(0, 75 - speed) * 2
    ability = max(1, ability)
    return (length_m * 1000) // ability


def mean(values):
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median(values):
    """Lower-middle median for odd counts, floored average for even counts."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile(values, percent):
    if not values:
        return 0
    ordered = sorted(values)
    index = ((len(ordered) - 1) * percent) // 100
    return ordered[index]


def outlier_count(values):
    if not values:
        return 0
    ceiling = mean(values) + 50
    count = 0
    for value in values:
        if value > ceiling:
            count += 1
    return count


def report_lines(reg, racer_id):
    """Profile a racer and attach an all-field statistical summary."""
    racer = reg.get(racer_id)
    if racer is None:
        return ["ERR NOT_FOUND"]
    speed, accel, handling = racer.effective()
    profile = ("PROFILE id={} vehicle={} setup={} speed={} accel={} handling={} "
               "points={} races={} best_ms={}").format(
                   racer.racer_id, racer.vehicle, racer.setup, speed, accel,
                   handling, racer.points, racer.races, racer.best_ms)
    points = [entry.points for entry in reg.all()]
    field = ("FIELD racers={} mean_points={} median_points={} p90_points={} outliers={}").format(
        len(points), mean(points), median(points), percentile(points, 90),
        outlier_count(points))
    return [profile, field]
