"""Integer-only collection aggregates and report rendering."""

import query
import ranking


def compute(books):
    count = len(books)
    if count == 0:
        return {
            "count": 0,
            "pages": 0,
            "avg": 0,
            "median": 0,
            "high": 0,
        }
    total_pages = 0
    total_rating = 0
    high = 0
    for book in books:
        total_pages += book.pages
        total_rating += book.rating
        if book.rating >= 80:
            high += 1
    ratings = ranking.sorted_ratings(books)
    if count % 2 == 1:
        median = ratings[count // 2]
    else:
        median = (ratings[count // 2 - 1] + ratings[count // 2]) // 2
    return {
        "count": count,
        "pages": total_pages,
        "avg": total_rating // count,
        "median": median,
        "high": high,
    }


def report(store, scope):
    books = query.collect(store, scope, 0, 10000)
    stats = compute(books)
    best = ranking.top_book(books)
    if best is None:
        return "REPORT %s 0 0 0 0 0 - -" % scope
    return "REPORT %s %d %d %d %d %d %s %s" % (
        scope,
        stats["count"],
        stats["pages"],
        stats["avg"],
        stats["median"],
        stats["high"],
        best.book_id,
        best.title,
    )
