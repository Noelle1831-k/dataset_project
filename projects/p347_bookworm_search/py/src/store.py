"""Entity model and in-memory library container."""

MAX_BOOKS = 2000


class Book:
    def __init__(self, book_id, title, author, year, pages, rating, tags):
        self.id = book_id
        self.title = title
        self.author = author
        self.year = year
        self.pages = pages
        self.rating = rating
        self.tags = list(tags)

    def tag_str(self):
        if len(self.tags) == 0:
            return "-"
        return ",".join(self.tags)

    def snapshot(self):
        return {
            "id": self.id,
            "title": self.title,
            "author": self.author,
            "year": self.year,
            "pages": self.pages,
            "rating": self.rating,
            "tags": list(self.tags),
        }

    def restore(self, snap):
        self.title = snap["title"]
        self.author = snap["author"]
        self.year = snap["year"]
        self.pages = snap["pages"]
        self.rating = snap["rating"]
        self.tags = list(snap["tags"])

    def field_text(self, field):
        if field == "title":
            return self.title
        if field == "author":
            return self.author
        if field == "year":
            return str(self.year)
        if field == "pages":
            return str(self.pages)
        if field == "rating":
            return str(self.rating)
        if field == "tags":
            return self.tag_str()
        return "-"


def make_book(book_id, title, author, year, pages, rating, tags):
    return Book(book_id, title, author, year, pages, rating, tags)


class Store:
    def __init__(self, capacity=MAX_BOOKS):
        self.capacity = capacity
        self.books = {}
        self.ids = []

    def count(self):
        return len(self.ids)

    def full(self):
        return len(self.ids) >= self.capacity

    def has(self, book_id):
        return book_id in self.books

    def get(self, book_id):
        return self.books.get(book_id)

    def insert(self, book):
        if self.has(book.id):
            return False
        if self.full():
            return False
        self.books[book.id] = book
        self.ids.append(book.id)
        self.ids.sort()
        return True

    def drop(self, book_id):
        book = self.books.pop(book_id, None)
        if book is None:
            return None
        self.ids = [item for item in self.ids if item != book_id]
        return book

    def reinsert(self, book):
        self.books[book.id] = book
        if book.id not in self.ids:
            self.ids.append(book.id)
            self.ids.sort()
        return True

    def all_books(self):
        result = []
        for book_id in self.ids:
            result.append(self.books[book_id])
        return result

    def clear(self):
        self.books = {}
        self.ids = []
