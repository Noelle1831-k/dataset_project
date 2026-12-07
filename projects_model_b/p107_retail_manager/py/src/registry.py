"""Indexed product repository with aggregate shelf counters."""

from domain import Product


class ProductRegistry:
    """Dictionary-backed catalog; SKU keys are unique and normalized lowercase."""

    def __init__(self):
        self._items = {}

    def clone(self):
        """Copy every product for an isolated journal snapshot."""
        other = ProductRegistry()
        for sku, product in self._items.items():
            other._items[sku] = product.clone()
        return other

    def get(self, sku):
        """Look up a product or return None."""
        return self._items.get(sku)

    def total_stock(self):
        """Sum on-hand quantities across the catalog."""
        total = 0
        for product in self._items.values():
            total += product.qty
        return total

    def products(self):
        """Return products sorted by SKU for deterministic scans."""
        return [self._items[key] for key in sorted(self._items)]

    def restock(self, sku, qty, cost, price):
        """Merge stock into a SKU and replace its latest cost and price."""
        product = self._items.get(sku)
        if product is None:
            product = Product(sku, qty, cost, price)
            self._items[sku] = product
        else:
            product.qty += qty
            product.cost = cost
            product.price = price
        return product
