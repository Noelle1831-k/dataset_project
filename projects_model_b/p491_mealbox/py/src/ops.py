try:
    from .domain import (
        DomainError,
        basket_totals,
        delivery_fee,
        new_item,
        new_subscriber,
        plan_budget,
        plan_capacity,
    )
except ImportError:
    from domain import (
        DomainError,
        basket_totals,
        delivery_fee,
        new_item,
        new_subscriber,
        plan_budget,
        plan_capacity,
    )
try:
    from . import metrics
except ImportError:
    import metrics


class OperationEngine:
    """Stateful command operations with policy checks and undo capture."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, uid, plan, zipcode):
        user = self.registry.add_user(new_subscriber(uid, plan, zipcode))
        return [metrics.render_register(user)]

    def catalog(self, item_id, restaurant, price, prep, slots):
        item = self.registry.add_item(new_item(item_id, restaurant, price, prep, slots))
        return [metrics.render_item(item)]

    def select(self, uid, item_id, qty):
        user = self.registry.get_user(uid)
        item = self.registry.get_item(item_id)
        proposed = dict(user.selections)
        proposed[item_id] = qty
        meals, subtotal = basket_totals(proposed, self.registry.menu)
        capacity = plan_capacity(user.plan)
        budget = plan_budget(user.plan)
        if meals > capacity:
            raise DomainError("LIMIT")
        if subtotal > budget:
            raise DomainError("BUDGET")
        self.journal.capture(user)
        user.selections = proposed
        user.version += 1
        return [metrics.render_basket("SELECT", user, item_id, qty, meals, subtotal)]

    def cancel(self, uid, item_id):
        user = self.registry.get_user(uid)
        if item_id not in user.selections:
            raise DomainError("EMPTY")
        proposed = dict(user.selections)
        del proposed[item_id]
        meals, subtotal = basket_totals(proposed, self.registry.menu)
        self.journal.capture(user)
        user.selections = proposed
        user.version += 1
        return [metrics.render_basket("CANCEL", user, item_id, 0, meals, subtotal)]

    def schedule(self, uid, day, window):
        user = self.registry.get_user(uid)
        _, subtotal = self.registry.basket(user)
        fee = delivery_fee(user.plan)
        self.journal.capture(user)
        user.day = day
        user.window = window
        user.version += 1
        return [metrics.render_schedule(user, fee, subtotal)]

    def rollback(self, uid):
        user = self.registry.get_user(uid)
        self.journal.restore(user)
        meals, subtotal = self.registry.basket(user)
        return [metrics.render_rollback(user, meals, subtotal)]
