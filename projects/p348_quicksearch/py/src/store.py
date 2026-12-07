"""In-memory book index and reading-list storage."""

CAPACITY = 512


def new_store():
    """Create the empty engine state."""
    return {"books": [], "reading": []}


def make_book(book_id, year, score, title, author, summary):
    """Build one normalized book record."""
    return {
        "id": book_id,
        "year": year,
        "score": score,
        "title": title,
        "author": author,
        "summary": summary,
    }


def find_index(state, book_id):
    """Locate the array index of a book id, or -1."""
    books = state["books"]
    i = 0
    while i < len(books):
        if books[i]["id"] == book_id:
            return i
        i += 1
    return -1


def find_book(state, book_id):
    """Return the book record for an id, or None."""
    idx = find_index(state, book_id)
    if idx < 0:
        return None
    return state["books"][idx]


def add_book(state, book):
    """Insert a book if the collection has room."""
    if len(state["books"]) >= CAPACITY:
        return False
    state["books"].append(book)
    return True


def remove_index(state, idx):
    """Delete one book by index and return it."""
    book = state["books"].pop(idx)
    return book


def is_reading(state, book_id):
    """Check whether an id is present in the reading list."""
    return book_id in state["reading"]


def add_reading(state, book_id):
    """Append an id to the reading list unless already present."""
    if is_reading(state, book_id):
        return False
    state["reading"].append(book_id)
    return True


def remove_reading(state, book_id):
    """Remove an id from the reading list, reporting presence."""
    if not is_reading(state, book_id):
        return False
    state["reading"].remove(book_id)
    return True
