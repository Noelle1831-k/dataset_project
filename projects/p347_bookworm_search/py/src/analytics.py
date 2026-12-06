"""Aggregate statistics and canonical output formatting."""

import ranking


def format_book(book):
    return (
        "BOOK " + book.id + "|" + book.title + "|" + book.author + "|" +
        str(book.year) + "|" + str(book.rating) + "|" + str(book.pages) + "|" +
        book.tag_str() + "|" + str(ranking.score(book))
    )


def median_pages(sorted_pages):
    size = len(sorted_pages)
    if size == 0:
        return 0
    middle = size // 2
    if size % 2 == 1:
        return sorted_pages[middle]
    return (sorted_pages[middle - 1] + sorted_pages[middle]) // 2


def top_tag(books):
    counts = {}
    for book in books:
        for tag in book.tags:
            counts[tag] = counts.get(tag, 0) + 1
    best_tag = "-"
    best_count = 0
    for tag in sorted(counts.keys()):
        if counts[tag] > best_count:
            best_count = counts[tag]
            best_tag = tag
    return best_tag


def compute_stats(books):
    result = {
        "count": len(books),
        "total_pages": 0,
        "avg_rating": 0,
        "median_pages": 0,
        "min_year": 0,
        "max_year": 0,
        "top_tag": "-",
    }
    if len(books) == 0:
        return result
    pages = []
    rating_sum = 0
    min_year = books[0].year
    max_year = books[0].year
    for book in books:
        result["total_pages"] += book.pages
        rating_sum += book.rating
        pages.append(book.pages)
        if book.year < min_year:
            min_year = book.year
        if book.year > max_year:
            max_year = book.year
    pages.sort()
    result["avg_rating"] = rating_sum // len(books)
    result["median_pages"] = median_pages(pages)
    result["min_year"] = min_year
    result["max_year"] = max_year
    result["top_tag"] = top_tag(books)
    return result


def format_stats(stats):
    return (
        "STATS " + str(stats["count"]) + "|" + str(stats["total_pages"]) + "|" +
        str(stats["avg_rating"]) + "|" + str(stats["median_pages"]) + "|" +
        str(stats["min_year"]) + "|" + str(stats["max_year"]) + "|" + stats["top_tag"]
    )
