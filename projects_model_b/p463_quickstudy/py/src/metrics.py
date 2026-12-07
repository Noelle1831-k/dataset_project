"""Integer statistical rollups and canonical output formatters."""


def compute_report(records):
    """Build the aggregate report dictionary from ordered records."""
    stats = {
        "count": 0, "pages": 0, "minutes": 0,
        "mean_rating": 0, "median_rating": 0,
        "min_rating": 0, "max_rating": 0,
    }
    count = len(records)
    if count == 0:
        return stats
    pages = 0
    minutes = 0
    total = 0
    ratings = []
    for record in records:
        pages += record.pages
        minutes += record.minutes
        total += record.rating
        ratings.append(record.rating)
    ratings.sort()
    middle = count // 2
    if count % 2 == 1:
        median = ratings[middle]
    else:
        median = (ratings[middle - 1] + ratings[middle]) // 2
    stats["count"] = count
    stats["pages"] = pages
    stats["minutes"] = minutes
    stats["mean_rating"] = total // count
    stats["median_rating"] = median
    stats["min_rating"] = ratings[0]
    stats["max_rating"] = ratings[count - 1]
    return stats


def format_row(record):
    """Render one FILTER row."""
    return ("ROW id=%s title=%s category=%s pages=%d rating=%d minutes=%d"
            % (record.sid, record.title, record.category,
               record.pages, record.rating, record.minutes))


def format_rank(position, record):
    """Render one LEADERBOARD line."""
    return "RANK %d id=%s rating=%d" % (position, record.sid, record.rating)


def format_report(stats):
    """Render the single REPORT line."""
    return ("REPORT count=%d pages=%d minutes=%d mean_rating=%d "
            "median_rating=%d min_rating=%d max_rating=%d"
            % (stats["count"], stats["pages"], stats["minutes"],
               stats["mean_rating"], stats["median_rating"],
               stats["min_rating"], stats["max_rating"]))
