"""Core book records, status derivation, and state snapshots."""


STATUS_NAMES = ("unread", "reading", "read")


class Book:
    def __init__(self, book_id, title, total, genre, priority):
        self.book_id = book_id
        self.title = title
        self.total = total
        self.genre = genre
        self.priority = priority
        self.pages_read = 0

    def status(self):
        if self.pages_read <= 0:
            return 0
        if self.pages_read >= self.total:
            return 2
        return 1

    def status_name(self):
        return STATUS_NAMES[self.status()]

    def progress_bps(self):
        if self.total <= 0:
            return 0
        return (self.pages_read * 10000) // self.total

    def clone(self):
        copy = Book(self.book_id, self.title, self.total, self.genre, self.priority)
        copy.pages_read = self.pages_read
        return copy


class Store:
    def __init__(self):
        self.books = {}
        self.goal = 0

    def add(self, book):
        self.books[book.book_id] = book

    def get(self, book_id):
        return self.books.get(book_id)

    def remove(self, book_id):
        return self.books.pop(book_id, None)

    def count(self):
        return len(self.books)

    def snapshot(self):
        return {
            "books": [book.clone() for book in self.books.values()],
            "goal": self.goal,
        }

    def restore(self, snapshot):
        self.books = {}
        for book in snapshot["books"]:
            self.books[book.book_id] = book.clone()
        self.goal = snapshot["goal"]
