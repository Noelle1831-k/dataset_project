"""Indexed product repository and aggregate inventory helpers."""

from domain import DomainError, PRODUCT_MAX, build_product, inventory_value


class Registry:
    """A deterministic keyed collection over the active store's products."""

    def __init__(self, state):
        self.state = state

    def attach(self, state):
        """Point the repository at a restored state after rollback."""
        self.state = state

    def count(self):
        """Return the number of listed products."""
        return len(self.state.products)

    def has(self, sku):
        """Tell whether a product key is already listed."""
        return sku in self.state.products

    def get(self, sku):
        """Look up a product or raise the stable not-found error."""
        item = self.state.products.get(sku)
        if item is None:
            raise DomainError("ERR NOT_FOUND")
        return item

    def add(self, sku, price, cost, stock):
        """Insert a checked product, refusing duplicates and overflow."""
        if self.has(sku):
            raise DomainError("ERR EXISTS")
        if self.count() >= PRODUCT_MAX:
            raise DomainError("ERR LIMIT")
        item = build_product(sku, price, cost, stock)
        self.state.products[sku] = item
        return item

    def sorted_products(self):
        """Return products in ascending SKU order for reproducible scans."""
        return [self.state.products[key] for key in sorted(self.state.products)]

    def inventory_value(self):
        """Return the cost basis of all stock currently on shelves."""
        return inventory_value(self.state.products)
