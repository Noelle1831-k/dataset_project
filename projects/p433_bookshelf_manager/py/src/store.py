"""Entity containers, indexes, and snapshot cloning for the bookshelf."""

MAX_BOOKS = 1024
MAX_SHELVES = 64
MAX_HISTORY = 64


class Shelf:
    def __init__(self, name, capacity):
        self.name = name
        self.capacity = capacity
        self.active = True

    def copy(self):
        return Shelf(self.name, self.capacity)


class Book:
    def __init__(self, book_id, shelf, rating, pages, title):
        self.book_id = book_id
        self.shelf = shelf
        self.rating = rating
        self.pages = pages
        self.title = title
        self.active = True

    def copy(self):
        return Book(self.book_id, self.shelf, self.rating, self.pages, self.title)


class Store:
    def __init__(self):
        self.shelves = {}
        self.books = {}

    def clone(self):
        saved = Store()
        for shelf in self.shelves.values():
            saved.shelves[shelf.name] = shelf.copy()
        for book in self.books.values():
            saved.books[book.book_id] = book.copy()
        return saved

    def restore(self, snapshot):
        self.shelves = snapshot.shelves
        self.books = snapshot.books

    def active_book_count(self):
        total = 0
        for book in self.books.values():
            if book.active:
                total += 1
        return total

    def shelf_count(self, name):
        total = 0
        for book in self.books.values():
            if book.active and book.shelf == name:
                total += 1
        return total

    def find_shelf(self, name):
        shelf = self.shelves.get(name)
        if shelf is not None and shelf.active:
            return shelf
        return None

    def find_book(self, book_id):
        book = self.books.get(book_id)
        if book is not None and book.active:
            return book
        return None
