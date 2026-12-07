"""Aggregate statistics and fixed report formatting."""


def top_author(state):
    """Return the author with most books, using deterministic tie-breakers."""
    totals = {}
    for book in state["books"]:
        author = book["author"]
        if author not in totals:
            totals[author] = [0, 0]
        totals[author][0] += 1
        totals[author][1] += book["score"]
    best = None
    for author in totals:
        count, total = totals[author]
        if best is None:
            best = (author, count, total)
        elif count > best[1]:
            best = (author, count, total)
        elif count == best[1] and total > best[2]:
            best = (author, count, total)
        elif count == best[1] and total == best[2] and author < best[0]:
            best = (author, count, total)
    return "-" if best is None else best[0]


def compute_stats(state):
    """Calculate count, score summary and lower median deterministically."""
    books = state["books"]
    count = len(books)
    reading = len(state["reading"])
    total = sum(book["score"] for book in books)
    mean = total // count if count > 0 else 0
    scores = sorted(book["score"] for book in books)
    median = scores[(count - 1) // 2] if count > 0 else 0
    author = top_author(state)
    return count, reading, total, mean, median, author


def format_stats(state):
    """Render the single STATS result line."""
    count, reading, total, mean, median, author = compute_stats(state)
    return "STATS books=%d reading=%d total_score=%d mean_score=%d median_score=%d top_author=%s" % (
        count,
        reading,
        total,
        mean,
        median,
        author,
    )
