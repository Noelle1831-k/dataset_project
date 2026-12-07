"""Offer container with id indexing, guards and integer pricing."""

MAX_OFFERS = 4096
COUPON_CAP = 9000


class Offer:
    """A single retailer listing for a product."""

    def __init__(self, oid, product, retailer, base, ship, coupon, stock, rating):
        self.oid = oid
        self.product = product
        self.retailer = retailer
        self.base = base
        self.ship = ship
        self.coupon = coupon
        self.stock = stock
        self.rating = rating

    def discounted(self):
        """Item subtotal after coupon, floored integer division."""
        return self.base - (self.base * self.coupon) // 10000

    def total(self):
        """Effective landed price in cents."""
        return self.discounted() + self.ship

    def buyable(self):
        """Only in-stock offers participate in ranking."""
        return self.stock > 0


class Store:
    """Insertion ordered map keyed by offer id."""

    def __init__(self, capacity=MAX_OFFERS):
        self.capacity = capacity
        self.items = {}
        self.order = []

    def size(self):
        return len(self.order)

    def full(self):
        return len(self.order) >= self.capacity

    def get(self, oid):
        if oid in self.items:
            return self.items[oid]
        return None

    def put(self, offer):
        """Insert a new offer, returning False on duplicate or overflow."""
        if offer.oid in self.items:
            return False
        if self.full():
            return False
        self.items[offer.oid] = offer
        self.order.append(offer.oid)
        return True

    def remove(self, oid):
        """Delete and return the offer, or None when absent."""
        if oid not in self.items:
            return None
        offer = self.items.pop(oid)
        trimmed = []
        for key in self.order:
            if key != oid:
                trimmed.append(key)
        self.order = trimmed
        return offer

    def all(self):
        rows = []
        for key in self.order:
            offer = self.items.get(key)
            if offer is not None:
                rows.append(offer)
        return rows

    def by_product(self, product):
        rows = []
        for offer in self.all():
            if offer.product == product:
                rows.append(offer)
        return rows

    def buyable_by_product(self, product):
        rows = []
        for offer in self.all():
            if offer.product == product and offer.buyable():
                rows.append(offer)
        return rows
