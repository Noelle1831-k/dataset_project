"""Integer statistics, outlier detection and report rendering."""
from domain import status_field
from lexer import LexError, parse_pairs


def percentile(sorted_values, rank):
    """Nearest-rank percentile over a pre-sorted non-empty sequence."""
    count = len(sorted_values)
    index = (rank * count + 99) // 100 - 1
    if index < 0:
        index = 0
    if index >= count:
        index = count - 1
    return sorted_values[index]


def median(sorted_values):
    """Lower-or-averaged integer median for odd and even populations."""
    count = len(sorted_values)
    mid = count // 2
    if count % 2 == 1:
        return sorted_values[mid]
    return (sorted_values[mid - 1] + sorted_values[mid]) // 2


class MetricsCalculator:
    """Rolls a population of books into canonical integer metrics."""

    OUTLIER_BAND = 200

    def __init__(self, books):
        self.books = list(books)

    def require_population(self):
        """Guard the empty case with the EMPTY error code."""
        if not self.books:
            raise LexError("EMPTY", "report")
        return self.books

    def ratings(self):
        """Ascending rating vector."""
        return sorted(book.rating for book in self.books)

    def summarize(self):
        """Compute the full metric bundle as a dictionary."""
        books = self.require_population()
        ratings = self.ratings()
        count = len(ratings)
        total = 0
        for value in ratings:
            total += value
        mean = total // count
        return {
            "count": count,
            "mean": mean,
            "median": median(ratings),
            "p90": percentile(ratings, 90),
            "outliers": sum(
                1 for value in ratings
                if value < mean - self.OUTLIER_BAND or value > mean + self.OUTLIER_BAND
            ),
            "pages_total": sum(book.pages for book in books),
            "top_genre": self.top_genre(books),
        }

    def top_genre(self, books):
        """Most frequent genre with a lexicographic tie-break."""
        counts = {}
        for book in books:
            counts[book.genre] = counts.get(book.genre, 0) + 1
        if not counts:
            return "-|0"
        best = None
        for genre, hits in counts.items():
            if best is None or hits > best[1] or (hits == best[1] and genre < best[0]):
                best = (genre, hits)
        return "{}|{}".format(best[0], best[1])

    def render(self):
        """Format metrics as the canonical REPORT line block."""
        data = self.summarize()
        return [
            "COUNT {}".format(data["count"]),
            "RATING_MEAN {}".format(data["mean"]),
            "RATING_MEDIAN {}".format(data["median"]),
            "RATING_P90 {}".format(data["p90"]),
            "OUTLIERS {}".format(data["outliers"]),
            "PAGES_TOTAL {}".format(data["pages_total"]),
            "TOP_GENRE {}".format(data["top_genre"]),
        ]


def select_population(books, tokens):
    """Apply REPORT's optional genre/status selection."""
    pairs = parse_pairs(tokens, ("genre", "status"))
    genre = pairs.get("genre", "").strip().lower()
    status = pairs.get("status", "").strip().lower()
    if "genre" in pairs and not genre:
        raise LexError("BAD_ARG", "genre")
    chosen = []
    for book in books:
        if genre and book.genre != genre:
            continue
        if status and book.status != status_field(status):
            continue
        chosen.append(book)
    if not chosen:
        raise LexError("EMPTY", "report")
    return chosen
