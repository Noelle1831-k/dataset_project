"""Deterministic multi-key ranking by progress, priority, and id."""


def rank_key(book):
    return (-book.progress_bps(), -book.priority, book.book_id)


def rank_books(books, limit):
    ordered = sorted(books, key=rank_key)
    lines = []
    position = 1
    for book in ordered:
        if position > limit:
            break
        lines.append(
            "RANK %d %s %d %d"
            % (position, book.book_id, book.progress_bps(), book.priority)
        )
        position += 1
    return lines


def is_better(left, right):
    if left.progress_bps() != right.progress_bps():
        return left.progress_bps() > right.progress_bps()
    if left.priority != right.priority:
        return left.priority > right.priority
    return left.book_id < right.book_id
