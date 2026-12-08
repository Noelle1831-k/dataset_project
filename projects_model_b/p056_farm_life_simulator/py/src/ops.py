"""Stateful domain operations, policy checks and journal-backed mutations."""

import domain
from lexer import LexError, optional_int, parse_int


class OperationEngine:
    """Executes mutating commands against a registry and records history."""

    def __init__(self, registry, journal):
        self.reg = registry
        self.journal = journal
        self.active = False

    def _name(self, raw, table, unknown_code):
        if raw is None:
            raise LexError("ERR MISSING_ARG")
        name = raw.lower()
        if not name.isalpha():
            raise LexError("ERR BAD_TYPE")
        if name not in table:
            raise LexError(unknown_code)
        return name

    def init(self, pairs):
        """Reset the farm from optional cash / plots / pens arguments."""
        cash = optional_int(pairs, "cash", 1000, 0, 100000)
        plots = optional_int(pairs, "plots", 4, 1, domain.MAX_PLOTS)
        pens = optional_int(pairs, "pens", 2, 1, domain.MAX_PENS)
        self.reg.reset(cash, plots, pens)
        self.journal.reset(self.reg)
        self.active = True
        return ["OK INIT cash=%d plots=%d pens=%d tick=0 season=spring weather=cloudy"
                % (cash, plots, pens)]

    def plant(self, pairs):
        """Sow a crop into an empty plot, charging the seed cost."""
        plot_id = parse_int(pairs.get("plot"), 1, domain.MAX_PLOTS)
        plot = self.reg.plot(plot_id)
        if plot is None:
            raise LexError("ERR NO_PLOT")
        crop = self._name(pairs.get("crop"), domain.CROP_TABLE, "ERR UNKNOWN_CROP")
        if plot["crop"]:
            raise LexError("ERR PLOT_BUSY")
        cost = domain.crop_cost(crop)
        if self.reg.cash < cost:
            raise LexError("ERR NO_CASH")
        self.reg.cash -= cost
        plot["crop"] = crop
        plot["progress"] = 0
        self.journal.push(self.reg)
        return ["OK PLANT plot=%d crop=%s cost=%d progress=0 tick=%d cash=%d"
                % (plot_id, crop, cost, self.reg.tick, self.reg.cash)]

    def raise_animal(self, pairs):
        """Stock an empty pen with livestock, charging the purchase cost."""
        pen_id = parse_int(pairs.get("pen"), 1, domain.MAX_PENS)
        pen = self.reg.pen(pen_id)
        if pen is None:
            raise LexError("ERR NO_PEN")
        animal = self._name(pairs.get("animal"), domain.ANIMAL_TABLE, "ERR UNKNOWN_ANIMAL")
        if pen["animal"]:
            raise LexError("ERR PEN_BUSY")
        cost = domain.animal_cost(animal)
        if self.reg.cash < cost:
            raise LexError("ERR NO_CASH")
        self.reg.cash -= cost
        pen["animal"] = animal
        pen["feed"] = 0
        pen["produced"] = 0
        pen["starved"] = 0
        self.journal.push(self.reg)
        return ["OK RAISE pen=%d animal=%s cost=%d tick=%d cash=%d"
                % (pen_id, animal, cost, self.reg.tick, self.reg.cash)]

    def tend(self, pairs):
        """Buy feed units for a stocked pen."""
        pen_id = parse_int(pairs.get("pen"), 1, domain.MAX_PENS)
        pen = self.reg.pen(pen_id)
        if pen is None:
            raise LexError("ERR NO_PEN")
        if not pen["animal"]:
            raise LexError("ERR PEN_EMPTY")
        amount = parse_int(pairs.get("amount"), 1, 50)
        cost = amount * domain.FEED_UNIT_COST
        if self.reg.cash < cost:
            raise LexError("ERR NO_CASH")
        self.reg.cash -= cost
        pen["feed"] += amount
        self.journal.push(self.reg)
        return ["OK TEND pen=%d amount=%d cost=%d feed=%d cash=%d"
                % (pen_id, amount, cost, pen["feed"], self.reg.cash)]

    def advance(self, pairs):
        """Advance the simulation clock, growing crops and feeding animals."""
        ticks = optional_int(pairs, "ticks", 1, 1, 60)
        harvested = 0
        produced = 0
        for _ in range(ticks):
            self.reg.tick += 1
            _, _, step = domain.weather_of(self.reg.tick)
            for plot in self.reg.plots:
                crop = plot["crop"]
                if not crop:
                    continue
                plot["progress"] += step
                need = domain.CROP_TABLE[crop][1]
                if plot["progress"] >= need:
                    self.reg.add_item(crop, domain.CROP_TABLE[crop][3])
                    plot["crop"] = ""
                    plot["progress"] = 0
                    harvested += 1
            for pen in self.reg.pens:
                animal = pen["animal"]
                if not animal:
                    continue
                consume = domain.ANIMAL_TABLE[animal][1]
                if pen["feed"] >= consume:
                    pen["feed"] -= consume
                    pen["produced"] += domain.ANIMAL_TABLE[animal][3]
                    self.reg.add_item(domain.ANIMAL_TABLE[animal][4],
                                      domain.ANIMAL_TABLE[animal][3])
                    produced += domain.ANIMAL_TABLE[animal][3]
                else:
                    pen["feed"] = 0
                    pen["starved"] += 1
        self.journal.push(self.reg)
        season, _ = domain.season_of(self.reg.tick)
        weather, _, _ = domain.weather_of(self.reg.tick)
        return ["OK ADVANCE tick=%d season=%s weather=%s harvested=%d produced=%d cash=%d"
                % (self.reg.tick, season, weather, harvested, produced, self.reg.cash)]

    def sell(self, pairs):
        """Liquidate inventory stock at the current deterministic market price."""
        raw = pairs.get("item")
        if raw is None:
            raise LexError("ERR MISSING_ARG")
        qty = parse_int(pairs.get("qty"), 1, 999)
        item = raw.lower()
        if not item.isalpha():
            raise LexError("ERR BAD_TYPE")
        if domain.item_base_price(item) is None:
            raise LexError("ERR UNKNOWN_ITEM")
        if not self.reg.take_item(item, qty):
            raise LexError("ERR NO_STOCK")
        unit = domain.unit_price(item, self.reg.tick)
        total = unit * qty
        self.reg.cash += total
        self.journal.push(self.reg)
        return ["OK SELL item=%s qty=%d unit=%d total=%d cash=%d"
                % (item, qty, unit, total, self.reg.cash)]
