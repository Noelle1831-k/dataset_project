"""Leaderboard scanning, multi-key ordering and summary rendering."""
from metrics import mastery_bp, summary_line


def build_leaderboard(registry, top, category, level):
    """Filter books, rank by mastery/count/level/id and append aggregates."""
    ranked = []
    for book_id in registry.ids():
        book = registry.get(book_id)
        if level is not None and book.level != level:
            continue
        if category is not None:
            if not any(p.category == category for p in book.phrases):
                continue
        attempts = sum(p.attempts for p in book.phrases)
        correct = sum(p.correct for p in book.phrases)
        best = mastery_bp(correct, attempts)
        ranked.append((-best, -len(book.phrases), -book.level,
                       book.book_id, best))
    ranked.sort()
    lines = []
    for index, row in enumerate(ranked[:top], 1):
        lines.append("TOP %d %s mastery=%d phrases=%d level=%d" % (
            index, row[3], row[4], -row[1], -row[2]))
    lines.append(summary_line([row[4] for row in ranked]))
    return lines
