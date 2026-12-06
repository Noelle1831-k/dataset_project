"""Book filtering, listing, and record formatting."""

from parser import parse_int, parse_status, parse_word, ParseError
import ranking


def select_books(store, status="all", genre=None):
    selected = []
    for book in store.books.values():
        if status != "all" and book.status_name() != status:
            continue
        if genre is not None and book.genre != genre:
            continue
        selected.append(book)
    return selected


def sort_by_id(books):
    return sorted(books, key=lambda book: book.book_id)


def format_book(book):
    return "BOOK %s %s %s %d %d %d %s" % (
        book.book_id,
        book.title,
        book.genre,
        book.pages_read,
        book.total,
        book.priority,
        book.status_name(),
    )


def run_list(store, tokens):
    status = "all"
    genre = None
    top = 0
    if len(tokens) >= 2:
        mode = tokens[1].upper()
        if mode == "STATUS" and len(tokens) == 3:
            status = parse_status(tokens[2])
        elif mode == "GENRE" and len(tokens) == 3:
            genre = parse_word(tokens[2])
        elif mode == "TOP" and len(tokens) == 3:
            top = parse_int(tokens[2], 1, 1000)
        else:
            raise ParseError("ERR SYNTAX")
    if top > 0:
        books = select_books(store, status, genre)
        return ranking.rank_books(books, top)
    books = sort_by_id(select_books(store, status, genre))
    return [format_book(book) for book in books]
