"""Indexed entity repository: plots, pens, inventory and aggregate counters."""

import domain


class Registry:
    """Mutable farm state with indexed lookups and rollup counters."""

    def __init__(self):
        self.reset(1000, 4, 2)

    def reset(self, cash, plot_count, pen_count):
        """Rebuild every slot from scratch."""
        self.tick = 0
        self.cash = cash
        self.plot_count = plot_count
        self.pen_count = pen_count
        self.plots = [domain.new_plot(i + 1) for i in range(plot_count)]
        self.pens = [domain.new_pen(i + 1) for i in range(pen_count)]
        self.inventory = {}

    def plot(self, plot_id):
        """Indexed plot lookup; None when the id is outside the farm."""
        if plot_id < 1 or plot_id > self.plot_count:
            return None
        return self.plots[plot_id - 1]

    def pen(self, pen_id):
        """Indexed pen lookup; None when the id is outside the farm."""
        if pen_id < 1 or pen_id > self.pen_count:
            return None
        return self.pens[pen_id - 1]

    def add_item(self, item, qty):
        self.inventory[item] = self.inventory.get(item, 0) + qty

    def take_item(self, item, qty):
        """Remove stock when available, returning False otherwise."""
        have = self.inventory.get(item, 0)
        if have < qty:
            return False
        left = have - qty
        if left == 0:
            del self.inventory[item]
        else:
            self.inventory[item] = left
        return True

    def stock(self, item):
        return self.inventory.get(item, 0)

    def planted(self):
        return [p for p in self.plots if p["crop"]]

    def stocked(self):
        return [p for p in self.pens if p["animal"]]

    def produced_total(self):
        total = 0
        for pen in self.pens:
            total += pen["produced"]
        return total

    def starved_total(self):
        total = 0
        for pen in self.pens:
            total += pen["starved"]
        return total

    def inventory_value(self, tick):
        """Valuate every held item at the current market unit price."""
        total = 0
        for item in sorted(self.inventory):
            total += self.inventory[item] * domain.unit_price(item, tick)
        return total

    def snapshot(self):
        """Encode an immutable copy of the whole farm for rollback."""
        plots = [(p["id"], p["crop"], p["progress"]) for p in self.plots]
        pens = [(p["id"], p["animal"], p["feed"], p["produced"], p["starved"])
                for p in self.pens]
        items = sorted(self.inventory.items())
        return (self.tick, self.cash, self.plot_count, self.pen_count,
                plots, pens, items)

    def restore(self, snap):
        """Rebuild this registry from a snapshot produced by snapshot()."""
        tick, cash, plot_count, pen_count, plots, pens, items = snap
        self.tick = tick
        self.cash = cash
        self.plot_count = plot_count
        self.pen_count = pen_count
        self.plots = [{"id": pid, "crop": crop, "progress": prog}
                      for pid, crop, prog in plots]
        self.pens = [{"id": pid, "animal": animal, "feed": feed,
                      "produced": produced, "starved": starved}
                     for pid, animal, feed, produced, starved in pens]
        self.inventory = dict(items)
