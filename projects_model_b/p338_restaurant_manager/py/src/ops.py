"""Stateful operations, policy checks and deterministic tick simulation."""
from lexer import parse_pairs, only_keys, bounded, parse_int, LexError
from domain import reset_game, clamp_reputation
from registry import Repository


class OperationEngine:
    """Applies domain mutations and records successful transactions."""
    def __init__(self):
        self.game = reset_game(0, 0)
        self.game.initialized = False

    def _n_arg(self, toks):
        if len(toks) == 1 and "=" not in toks[0]:
            return parse_int(toks[0])
        pairs = parse_pairs(toks)
        only_keys(pairs, ("n",))
        return parse_int(pairs.get("n", ""))

    def _init(self, toks, journal):
        pairs = parse_pairs(toks)
        only_keys(pairs, ("budget", "seats"))
        budget = bounded(pairs, "budget", 0, 10000000)
        seats = bounded(pairs, "seats", 1, 100)
        self.game = reset_game(budget, seats)
        journal.start(budget, seats)
        return "OK INIT budget=%d seats=%d" % (budget, seats)

    def _staff(self, toks, journal, record):
        if not self.game.initialized:
            raise LexError("NO_INIT")
        if not toks:
            raise LexError("SYNTAX")
        action = toks[0].upper()
        pairs = parse_pairs(toks[1:])
        repo = Repository(self.game)
        ident = pairs.get("id", "")
        if action == "REMOVE":
            only_keys(pairs, ("id",))
            repo.remove_staff(ident)
            if record:
                journal.record(["STAFF"] + list(toks))
            return "OK STAFF_REMOVE id=%s total=%d" % (ident, len(self.game.staff))
        if action != "ADD":
            raise LexError("BAD_ARG")
        only_keys(pairs, ("id", "skill", "wage"))
        skill = bounded(pairs, "skill", 0, 100)
        wage = bounded(pairs, "wage", 0, 1000)
        repo.add_staff(ident, skill, wage)
        if record:
            journal.record(["STAFF"] + list(toks))
        return "OK STAFF_ADD id=%s total=%d" % (ident, len(self.game.staff))

    def _menu(self, toks, journal, record):
        if not self.game.initialized:
            raise LexError("NO_INIT")
        if not toks:
            raise LexError("SYNTAX")
        action = toks[0].upper()
        pairs = parse_pairs(toks[1:])
        repo = Repository(self.game)
        ident = pairs.get("id", "")
        if action == "REMOVE":
            only_keys(pairs, ("id",))
            repo.remove_menu(ident)
            if record:
                journal.record(["MENU"] + list(toks))
            return "OK MENU_REMOVE id=%s total=%d" % (ident, len(self.game.menu))
        if action != "ADD":
            raise LexError("BAD_ARG")
        only_keys(pairs, ("id", "price", "cost", "quality"))
        price = bounded(pairs, "price", 1, 1000)
        cost = bounded(pairs, "cost", 0, 1000)
        quality = bounded(pairs, "quality", 0, 100)
        repo.add_menu(ident, price, cost, quality)
        if record:
            journal.record(["MENU"] + list(toks))
        return "OK MENU_ADD id=%s total=%d" % (ident, len(self.game.menu))

    def _step(self, toks, journal, record):
        if not self.game.initialized:
            raise LexError("NO_INIT")
        count = self._n_arg(toks)
        if count < 1 or count > 30:
            raise LexError("RANGE")
        if not self.game.staff or not self.game.menu:
            raise LexError("EMPTY")
        repo = Repository(self.game)
        for offset in range(count):
            stamp = self.game.tick + offset + 1
            demand = 10 + self.game.reputation // 50 + (stamp * 7) % 13
            capacity = self.game.seats + repo.skill_total() // 25
            served = min(demand, capacity)
            average_quality = sum(x.quality for x in self.game.menu) // len(self.game.menu)
            wages = repo.wages()
            sales = 0
            food = 0
            for slot in range(served):
                dish = self.game.menu[(stamp + slot) % len(self.game.menu)]
                dish.sold += 1
                dish.revenue += dish.price
                dish.food_cost += dish.cost
                sales += dish.price
                food += dish.cost
            self.game.revenue += sales
            self.game.cost += food + wages
            self.game.budget += sales - food - wages
            self.game.served += served
            self.game.turned += demand - served
            if average_quality >= 75:
                self.game.reputation += 3
            elif average_quality >= 50:
                self.game.reputation += 1
            else:
                self.game.reputation -= 2
            if demand - served > capacity // 2:
                self.game.reputation -= 1
            self.game.reputation = clamp_reputation(self.game.reputation)
            self.game.tick = stamp
        if record:
            journal.record(["STEP", "n=%d" % count])
        return "OK STEP tick=%d served=%d turned=%d budget=%d reputation=%d" % (
            self.game.tick, self.game.served, self.game.turned,
            self.game.budget, self.game.reputation)

    def restore(self, journal):
        budget, seats = journal.baseline()
        self.game = reset_game(budget, seats)
        for event in journal.events:
            self.handle(list(event), journal, record=False)

    def _rollback(self, toks, journal):
        if not self.game.initialized:
            raise LexError("NO_INIT")
        count = self._n_arg(toks)
        remaining = journal.rollback(count)
        self.restore(journal)
        return "OK ROLLBACK n=%d events=%d tick=%d" % (
            count, remaining, self.game.tick)

    def handle(self, toks, journal, record=True):
        if not toks:
            return None
        cmd = toks[0].upper()
        if cmd == "INIT":
            return self._init(toks[1:], journal)
        if cmd == "STAFF":
            return self._staff(toks[1:], journal, record)
        if cmd == "MENU":
            return self._menu(toks[1:], journal, record)
        if cmd == "STEP":
            return self._step(toks[1:], journal, record)
        if cmd == "ROLLBACK":
            return self._rollback(toks[1:], journal)
        raise LexError("SYNTAX")
