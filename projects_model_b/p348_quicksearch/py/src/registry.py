"""Indexed repository for book entities."""


class Registry:
    """Dictionary-backed entity store with snapshot helpers."""

    def __init__(self):
        self._books = {}

    def add(self, book):
        """Insert a book by its numeric identity."""
        self._books[book.id] = book

    def get(self, book_id):
        """Look up one book, returning None when absent."""
        return self._books.get(book_id)

    def replace(self, book):
        """Replace an existing entity while preserving its identity key."""
        self._books[book.id] = book

    def remove(self, book_id):
        """Delete an entity and return whether it existed."""
        if book_id not in self._books:
            return False
        del self._books[book_id]
        return True

    def contains(self, book_id):
        """Check identity presence without materializing the entity."""
        return book_id in self._books

    def all_books(self):
        """Return the live entity collection for read-only traversal."""
        return list(self._books.values())

    def size(self):
        """Return the number of indexed books."""
        return len(self._books)

    def snapshot(self):
        """Copy every entity deeply enough to replay a rollback."""
        return [book.copy() for book in self._books.values()]

    def restore(self, snapshot):
        """Replace repository contents from a prior snapshot."""
        self._books = {}
        for book in snapshot:
            self._books[book.id] = book.copy()
