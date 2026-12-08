"""Indexed repositories and aggregate roster counters."""
from lexer import LexError
from domain import make_staff, make_menu


class Repository:
    """Small indexed store over the lists held by Game."""
    def __init__(self, game):
        self.game = game

    def find_staff(self, ident):
        for item in self.game.staff:
            if item.id == ident:
                return item
        return None

    def find_menu(self, ident):
        for item in self.game.menu:
            if item.id == ident:
                return item
        return None

    def add_staff(self, ident, skill, wage):
        if self.find_staff(ident) is not None:
            raise LexError("DUPLICATE")
        item = make_staff(ident, skill, wage)
        self.game.staff.append(item)
        return item

    def add_menu(self, ident, price, cost, quality):
        if self.find_menu(ident) is not None:
            raise LexError("DUPLICATE")
        item = make_menu(ident, price, cost, quality)
        self.game.menu.append(item)
        return item

    def remove_staff(self, ident):
        item = self.find_staff(ident)
        if item is None:
            raise LexError("NOT_FOUND")
        self.game.staff.remove(item)

    def remove_menu(self, ident):
        item = self.find_menu(ident)
        if item is None:
            raise LexError("NOT_FOUND")
        self.game.menu.remove(item)

    def wages(self):
        return sum(item.wage for item in self.game.staff)

    def skill_total(self):
        return sum(item.skill for item in self.game.staff)
