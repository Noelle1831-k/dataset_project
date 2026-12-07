"""stdin to stdout command router for the Retail Empire engine."""

import sys

from analytics import stats_lines
from history import History, rollback
from mutations import OpError, op_add, op_buy, op_init, op_market
from mutations import op_price, op_step
from parser import MAX_MONEY, MAX_PRICE, MAX_UNITS, ParseError
from parser import expect_args, parse_command, parse_int, parse_word, tokenize
from query import by_category, sorted_products
from ranking import rank_products

HISTORY_LIMIT = 200
MAX_NAME = 24


class Engine:
    """Owns the store state and the undo stack."""

    def __init__(self):
        self.store = None
        self.history = History(HISTORY_LIMIT)

    def require_store(self):
        if self.store is None:
            raise ParseError("ERR NO_INIT")
        return self.store

    def mutate(self, action):
        snapshot = self.store.snapshot()
        self.history.push(snapshot)
        try:
            return action()
        except OpError:
            self.history.pop()
            raise

    def dispatch(self, verb, args):
        if verb == "QUIT":
            expect_args(args, 0)
            return ["BYE"], True
        if verb == "INIT":
            expect_args(args, 2)
            cash = parse_int(args[0], 0, MAX_MONEY, "ERR RANGE")
            capacity = parse_int(args[1], 1, MAX_UNITS, "ERR RANGE")
            self.store, lines = op_init(cash, capacity)
            self.history.clear()
            return lines, False

        store = self.require_store()

        if verb == "ADD":
            expect_args(args, 6)
            sku = parse_int(args[0], 1, MAX_UNITS, "ERR RANGE")
            name = parse_word(args[1], MAX_NAME)
            price = parse_int(args[2], 1, MAX_PRICE, "ERR RANGE")
            cost = parse_int(args[3], 1, MAX_PRICE, "ERR RANGE")
            stock = parse_int(args[4], 0, MAX_UNITS, "ERR RANGE")
            category = parse_word(args[5], 16).lower()
            return self.mutate(
                lambda: op_add(store, sku, name, price, cost, stock, category)), False

        if verb == "PRICE":
            expect_args(args, 2)
            sku = parse_int(args[0], 1, MAX_UNITS, "ERR RANGE")
            price = parse_int(args[1], 1, MAX_PRICE, "ERR RANGE")
            return self.mutate(lambda: op_price(store, sku, price)), False

        if verb == "BUY":
            expect_args(args, 2)
            sku = parse_int(args[0], 1, MAX_UNITS, "ERR RANGE")
            qty = parse_int(args[1], 1, MAX_UNITS, "ERR RANGE")
            return self.mutate(lambda: op_buy(store, sku, qty)), False

        if verb == "MARKET":
            expect_args(args, 1)
            budget = parse_int(args[0], 1, MAX_MONEY, "ERR RANGE")
            return self.mutate(lambda: op_market(store, budget)), False

        if verb == "STEP":
            expect_args(args, 0)
            return self.mutate(lambda: op_step(store)), False

        if verb == "UNDO":
            expect_args(args, 0)
            if not rollback(self.history, store):
                raise OpError("ERR NO_HISTORY")
            return ["OK UNDO %d" % store.turn], False

        if verb == "RANK":
            if len(args) != 1 and len(args) != 2:
                raise ParseError("ERR ARGS")
            limit = parse_int(args[0], 0, MAX_UNITS, "ERR RANGE")
            products = sorted_products(store)
            if len(args) == 2:
                category = parse_word(args[1], 16).lower()
                products = by_category(store, category)
            return rank_products(products, limit), False

        if verb == "STATS":
            expect_args(args, 0)
            return stats_lines(store, sorted_products(store)), False

        raise ParseError("ERR UNKNOWN")


def main():
    engine = Engine()
    for raw in sys.stdin:
        words = tokenize(raw)
        if not words:
            continue
        try:
            verb, args = parse_command(words)
            lines, stop = engine.dispatch(verb, args)
        except (ParseError, OpError) as err:
            print(err.code)
            continue
        for text in lines:
            print(text)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
