"""Statistical rollups and canonical response formatting."""


def percentile(sorted_values, basis):
    """Nearest-rank percentile using an exact integer index."""
    if not sorted_values:
        return 0
    index = ((len(sorted_values) - 1) * basis) // 100
    return sorted_values[index]


def compute_stats(drivers):
    """Compute count, runs, floor mean, median, p90 and maximum best score."""
    scores = sorted(driver.best for driver in drivers)
    count = len(drivers)
    runs = sum(driver.runs for driver in drivers)
    if count == 0:
        return {"drivers": 0, "runs": 0, "mean": 0, "median": 0,
                "p90": 0, "max": 0}
    total = sum(scores)
    middle = count // 2
    if count % 2 == 1:
        median = scores[middle]
    else:
        median = (scores[middle - 1] + scores[middle]) // 2
    return {"drivers": count, "runs": runs, "mean": total // count,
            "median": median, "p90": percentile(scores, 90),
            "max": scores[-1]}


def format_item(driver):
    """Render one filtered driver row."""
    return "ITEM %s %d %s" % (driver.ident, driver.best, driver.car)


def format_rank(position, driver):
    """Render one leaderboard row."""
    return "RANK %d %s %d %s" % (position, driver.ident, driver.best, driver.car)


def format_stats(stats):
    """Render the aggregate STATS response on one line."""
    return ("OK STATS drivers=%d runs=%d mean=%d median=%d p90=%d max=%d" %
            (stats["drivers"], stats["runs"], stats["mean"],
             stats["median"], stats["p90"], stats["max"]))
