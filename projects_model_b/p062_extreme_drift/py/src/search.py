"""Predicate filtering, range scans and multi-key leaderboards."""

CLASS_FILTERS = ("ALL", "RWD", "AWD", "FWD")


def rank_key(driver):
    """Canonical ordering: total desc, best desc, id asc."""
    return (-driver.total, -driver.best, driver.driver_id)


def filter_drivers(drivers, min_total, car_class):
    """Select drivers at or above a score floor, optionally by class."""
    rows = []
    for driver in drivers:
        if driver.total < min_total:
            continue
        if car_class != "ALL" and driver.car_class != car_class:
            continue
        rows.append(driver)
    rows.sort(key=rank_key)
    lines = ["FILTER count=%d" % len(rows)]
    for driver in rows:
        lines.append("ROW id=%s total=%d best=%d class=%s"
                     % (driver.driver_id, driver.total, driver.best, driver.car_class))
    return lines


def leaderboard(drivers, k):
    """Top-K ordered roster slice with dense 1-based ranks."""
    rows = sorted(drivers, key=rank_key)
    if len(rows) > k:
        rows = rows[:k]
    lines = ["LEADERBOARD count=%d" % len(rows)]
    for index, driver in enumerate(rows):
        lines.append("RANK rank=%d id=%s total=%d best=%d"
                     % (index + 1, driver.driver_id, driver.total, driver.best))
    return lines


def count_below(drivers, threshold):
    """Count drivers that have run but sit under a cumulative score floor."""
    count = 0
    for driver in drivers:
        if driver.runs > 0 and driver.total < threshold:
            count += 1
    return count
