try:
    from .domain import DomainError, basket_totals
except ImportError:
    from domain import DomainError, basket_totals


class Registry:
    """Indexed repository for subscribers and the shared menu catalog."""

    def __init__(self):
        self.users = {}
        self.menu = {}
        self.restaurant_index = {}

    def add_user(self, user):
        if user.uid in self.users:
            raise DomainError("EXISTS")
        self.users[user.uid] = user
        return user

    def get_user(self, uid):
        user = self.users.get(uid)
        if user is None:
            raise DomainError("NOT_FOUND")
        return user

    def add_item(self, item):
        if item.item_id in self.menu:
            raise DomainError("EXISTS")
        self.menu[item.item_id] = item
        self.restaurant_index.setdefault(item.restaurant, []).append(item.item_id)
        return item

    def get_item(self, item_id):
        item = self.menu.get(item_id)
        if item is None:
            raise DomainError("NOT_FOUND")
        return item

    def basket(self, user):
        return basket_totals(user.selections, self.menu)

    def subscriber_count(self):
        return len(self.users)


def lookup_or_error(registry, uid):
    """Lookup helper kept separate for explicit call-site intent."""
    return registry.get_user(uid)
