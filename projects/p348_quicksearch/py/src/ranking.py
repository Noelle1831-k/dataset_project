"""Deterministic relevance scoring and multi-key ordering."""


def count_occurrences(haystack, needle):
    """Count non-overlapping occurrences in an already lowercase string."""
    count = 0
    pos = 0
    step = len(needle)
    while step > 0:
        found = haystack.find(needle, pos)
        if found < 0:
            break
        count += 1
        pos = found + step
    return count


def book_relevance(book, needle):
    """Weighted hit count: title 5, author 3, summary 2."""
    title_hits = count_occurrences(book["title"].lower(), needle)
    author_hits = count_occurrences(book["author"].lower(), needle)
    summary_hits = count_occurrences(book["summary"].lower(), needle)
    return title_hits * 5 + author_hits * 3 + summary_hits * 2


def sort_search(matches):
    """Sort (book, relevance) pairs by relevance, score, then id."""
    return sorted(matches, key=lambda pair: (-pair[1], -pair[0]["score"], pair[0]["id"]))


def sort_list(books):
    """Sort books by publication year, then ascending id."""
    return sorted(books, key=lambda book: (book["year"], book["id"]))
