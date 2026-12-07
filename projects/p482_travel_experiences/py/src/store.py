from parser import CATEGORIES

MAX_EXP = 256
MAX_BOOK = 1024
MAX_HIST = 128


class Experience:
    __slots__ = ("eid", "name", "cat", "loc", "dur", "cost", "seats",
                 "rating", "reviews", "booked", "active")

    def __init__(self, eid, name, cat, loc, dur, cost, seats, rating):
        self.eid = eid
        self.name = name
        self.cat = cat
        self.loc = loc
        self.dur = dur
        self.cost = cost
        self.seats = seats
        self.rating = rating
        self.reviews = 0
        self.booked = 0
        self.active = True

    def clone(self):
        copy = Experience(self.eid, self.name, self.cat, self.loc,
                          self.dur, self.cost, self.seats, self.rating)
        copy.reviews = self.reviews
        copy.booked = self.booked
        copy.active = self.active
        return copy

    def line(self):
        return "EXP %s %s %s %s %d %d %d %d" % (
            self.eid, self.name, self.cat, self.loc,
            self.dur, self.cost, self.rating, self.seats)


class Booking:
    __slots__ = ("bid", "eid", "qty", "cost", "active")

    def __init__(self, bid, eid, qty, cost):
        self.bid = bid
        self.eid = eid
        self.qty = qty
        self.cost = cost
        self.active = True

    def clone(self):
        copy = Booking(self.bid, self.eid, self.qty, self.cost)
        copy.active = self.active
        return copy


class Store:
    def __init__(self):
        self.exps = []
        self.books = []
        self.next_book = 1
        self.prefs = {cat: 0 for cat in CATEGORIES}

    def find(self, eid):
        for exp in self.exps:
            if exp.active and exp.eid == eid:
                return exp
        return None

    def find_any(self, eid):
        for exp in self.exps:
            if exp.eid == eid:
                return exp
        return None

    def find_booking(self, bid):
        for book in self.books:
            if book.active and book.bid == bid:
                return book
        return None

    def free_exp_slot(self):
        for i, exp in enumerate(self.exps):
            if not exp.active:
                return i
        if len(self.exps) < MAX_EXP:
            return len(self.exps)
        return -1

    def put(self, exp):
        slot = self.free_exp_slot()
        if slot < 0:
            return False
        if slot == len(self.exps):
            self.exps.append(exp)
        else:
            self.exps[slot] = exp
        return True

    def free_book_slot(self):
        if len(self.books) < MAX_BOOK:
            return len(self.books)
        return -1

    def put_booking(self, book):
        slot = self.free_book_slot()
        if slot < 0:
            return False
        if slot == len(self.books):
            self.books.append(book)
        else:
            self.books[slot] = book
        return True

    def counts(self):
        live = 0
        for exp in self.exps:
            if exp.active:
                live += 1
        return live
