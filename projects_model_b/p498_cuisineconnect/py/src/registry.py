"""Indexed repository for dishes and orders."""
import copy
from domain import DomainError, Dish, Order


class Registry:
    """In-memory indexes with explicit duplicate and lookup protection."""

    def __init__(self):
        self.dishes = {}
        self.orders = {}

    def add_dish(self, dish):
        if dish.did in self.dishes:
            raise DomainError("DUP_ID")
        if not isinstance(dish, Dish):
            raise DomainError("BAD_ENTITY")
        self.dishes[dish.did] = dish

    def add_order(self, order):
        if order.oid in self.orders:
            raise DomainError("DUP_ID")
        if order.did not in self.dishes:
            raise DomainError("NOT_FOUND")
        self.orders[order.oid] = order

    def get_dish(self, did):
        dish = self.dishes.get(did)
        if dish is None:
            raise DomainError("NOT_FOUND")
        return dish

    def get_order(self, oid):
        order = self.orders.get(oid)
        if order is None:
            raise DomainError("NOT_FOUND")
        return order

    def put_order(self, order):
        if order.oid not in self.orders:
            raise DomainError("NOT_FOUND")
        self.orders[order.oid] = order

    def dish_list(self):
        return [self.dishes[key] for key in sorted(self.dishes)]

    def order_list(self):
        return [self.orders[key] for key in sorted(self.orders)]

    def active_orders(self):
        return [order for order in self.order_list() if order.status == "active"]

    def counts(self):
        active = len(self.active_orders())
        return len(self.dishes), len(self.orders), active, len(self.orders) - active

    def export(self):
        return {"dishes": copy.deepcopy(self.dishes), "orders": copy.deepcopy(self.orders)}

    def restore(self, state):
        self.dishes = copy.deepcopy(state["dishes"])
        self.orders = copy.deepcopy(state["orders"])
