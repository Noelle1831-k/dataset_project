"""Deterministic statistical rollups and canonical output formatters."""


def lower_median(values):
    """Return the lower median of a sorted integer sequence."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def percentile(values, percent):
    """Return the nearest-rank percentile using integer ceiling arithmetic."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (percent * len(ordered) + 99) // 100
    return ordered[max(0, rank - 1)]


def evaluate_metrics(books):
    """Compute all report fields from a result collection."""
    count = len(books)
    if count == 0:
        return {"count": 0, "mean_rating": 0, "median_year": 0,
                "p90_words": 0, "spread": 0}
    ratings = [book.rating for book in books]
    years = [book.year for book in books]
    words = [book.words for book in books]
    return {
        "count": count,
        "mean_rating": sum(ratings) // count,
        "median_year": lower_median(years),
        "p90_words": percentile(words, 90),
        "spread": max(ratings) - min(ratings),
    }


def render_book(book, score):
    """Render one canonical result row."""
    return "RESULT %d %d %s %s %d %s %d %d" % (
        book.id, score, book.title, book.author, book.year,
        book.genre, book.words, book.rating)


def render_stats(report):
    """Render the fixed-width integer statistics footer."""
    return "STATS count=%d mean_rating=%d median_year=%d p90_words=%d spread=%d" % (
        report["count"], report["mean_rating"], report["median_year"],
        report["p90_words"], report["spread"])


def render_header(kind, count):
    """Render a result-set header line."""
    return "%s %d" % (kind, count)
