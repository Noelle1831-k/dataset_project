"""Core retail containers, capacity limits and snapshot helpers."""

CATEGORY_FACTORS = {
    "grocery": 12,
    "electronics": 8,
    "apparel": 10,
    "other": 10,
}
DEFAULT_CATEGORY = "other"


def category_factor(category):
    if category in CATEGORY_FACTORS:
        return CATEGORY_FACTORS[category]
    return CATEGORY_FACTORS[DEFAULT_CATEGORY]


class Product:
    """One product line with its own inventory and sales ledger."""

    __slots__ = ("sku", "name", "price", "cost", "stock", "category",
                 "sold", "revenue")

    def __init__(self, sku, name, price, cost, stock, category):
        self.sku = sku
        self.name = name
        self.price = price
        self.cost = cost
        self.stock = stock
        self.category = category if category in CATEGORY_FACTORS else DEFAULT_CATEGORY
        self.sold = 0
        self.revenue = 0

    def clone(self):
        copy = Product(self.sku, self.name, self.price, self.cost,
                       self.stock, self.category)
        copy.sold = self.sold
        copy.revenue = self.revenue
        return copy


class Store:
    """Whole shop state: cash, capacity and the product index."""

    __slots__ = ("cash", "capacity", "turn", "awareness", "products",
                 "overhead_paid", "marketing_spent")

    def __init__(self, cash, capacity):
        self.cash = cash
        self.capacity = capacity
        self.turn = 0
        self.awareness = 0
        self.products = {}
        self.overhead_paid = 0
        self.marketing_spent = 0

    def total_stock(self):
        total = 0
        for product in self.products.values():
            total += product.stock
        return total

    def free_capacity(self):
        return self.capacity - self.total_stock()

    def find(self, sku):
        return self.products.get(sku)

    def add(self, product):
        self.products[product.sku] = product

    def snapshot(self):
        copy = Store(self.cash, self.capacity)
        copy.turn = self.turn
        copy.awareness = self.awareness
        copy.overhead_paid = self.overhead_paid
        copy.marketing_spent = self.marketing_spent
        for sku, product in self.products.items():
            copy.products[sku] = product.clone()
        return copy

    def restore(self, other):
        self.cash = other.cash
        self.capacity = other.capacity
        self.turn = other.turn
        self.awareness = other.awareness
        self.overhead_paid = other.overhead_paid
        self.marketing_spent = other.marketing_spent
        self.products = {}
        for sku, product in other.products.items():
            self.products[sku] = product.clone()
