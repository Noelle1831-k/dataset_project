"""Product entities, exact margin arithmetic, and the mutable catalog."""


def trunc_div(numerator, denominator):
    if denominator == 0:
        return 0
    if numerator < 0:
        return -((-numerator) // denominator)
    return numerator // denominator


def margin_bp(revenue, cost):
    profit = revenue - cost
    return trunc_div(profit * 10000, revenue)


class Product:
    __slots__ = ("pid", "name", "revenue", "cost", "category")

    def __init__(self, pid, name, revenue, cost, category):
        self.pid = pid
        self.name = name
        self.revenue = revenue
        self.cost = cost
        self.category = category

    def profit(self):
        return self.revenue - self.cost

    def margin(self):
        return margin_bp(self.revenue, self.cost)

    def snapshot(self):
        return (self.pid, self.name, self.revenue, self.cost, self.category)


class Store:
    def __init__(self):
        self.items = {}

    def count(self):
        return len(self.items)

    def get(self, pid):
        return self.items.get(pid)

    def add(self, product):
        if product.pid in self.items:
            return False
        self.items[product.pid] = product
        return True

    def remove(self, pid):
        return self.items.pop(pid, None)

    def replace(self, snapshot):
        pid, name, revenue, cost, category = snapshot
        self.items[pid] = Product(pid, name, revenue, cost, category)

    def restore(self, snapshot):
        self.replace(snapshot)

    def values(self):
        return list(self.items.values())
