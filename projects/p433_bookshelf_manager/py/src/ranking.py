"""Deterministic multi-key ordering and best-book selection."""

def order_key(book):
    return (-book.rating, book.title, book.book_id)


def sort_books(books):
    return sorted(books, key=order_key)


def rank_top(books, count=1):
    ordered = sort_books(books)
    selected = []
    index = 0
    while index < len(ordered) and index < count:
        selected.append(ordered[index])
        index += 1
    return selected


def top_book(books):
    if not books:
        return None
    return sort_books(books)[0]


def sorted_ratings(books):
    if not books:
        return []
    values = []
    for book in books:
        values.append(book.rating)
    values.sort()
    return values
