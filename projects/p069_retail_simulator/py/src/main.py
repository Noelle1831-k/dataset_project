"""Retail simulator stdin/stdout command dispatcher."""

import sys

from parser import MAX_CASH, MAX_DAYS, MAX_HISTORY, MAX_PRICE, MAX_STOCK
from parser import as_error, is_word, parse_int, split_line
from store import create_store, empty_store
from mutations import add_product, advance_days, delete_product, update_product
from history import undo_last
from query import run_query


def fail(code):
    print(as_error(code))


def do_init(args, state):
    if len(args) != 3:
        return empty_store(), "ERR ARG_COUNT"
    cash, err = parse_int(args[0], 0, MAX_CASH)
    if err:
        return empty_store(), err
    cap, err = parse_int(args[1], 1, 50)
    if err:
        return empty_store(), err
    fee, err = parse_int(args[2], 0, MAX_PRICE)
    if err:
        return empty_store(), err
    store = create_store(cash, cap, fee)
    print("OK INIT cash={0} capacity={1} fee={2}".format(cash, cap, fee))
    return store, ""


def run_command(tokens, state):
    command = tokens[0]
    if command == "INIT":
        store, err = do_init(tokens[1:], state)
        if err == "":
            return store
        fail(err)
        return state
    if not state["ready"]:
        fail("ERR NO_INIT")
        return state
    if command == "ADD":
        if len(tokens) != 7:
            fail("ERR ARG_COUNT")
            return state
        pid, name, category = tokens[1], tokens[2], tokens[3]
        if not is_word(pid) or not is_word(name) or not is_word(category):
            fail("ERR WORD")
            return state
        cost, err = parse_int(tokens[4], 1, MAX_PRICE)
        price, err2 = parse_int(tokens[5], 1, MAX_PRICE)
        stock, err3 = parse_int(tokens[6], 0, MAX_STOCK)
        if err or err2 or err3:
            fail(err or err2 or err3)
            return state
        err = add_product(state, pid, name, category, cost, price, stock)
        if err:
            fail(err)
        else:
            print("OK ADD id={0} stock={1} cash={2}".format(pid, stock, state["cash"]))
        return state
    if command == "UPDATE":
        if len(tokens) != 5:
            fail("ERR ARG_COUNT")
            return state
        if not is_word(tokens[1]):
            fail("ERR WORD")
            return state
        price, err = parse_int(tokens[2], 1, MAX_PRICE)
        stock, err2 = parse_int(tokens[3], 0, MAX_STOCK)
        promo, err3 = parse_int(tokens[4], 0, 9000)
        if err or err2 or err3:
            fail(err or err2 or err3)
            return state
        err = update_product(state, tokens[1], price, stock, promo)
        if err:
            fail(err)
        else:
            print("OK UPDATE id={0} price={1} stock={2} promo={3} cash={4}".format(
                tokens[1], price, stock, promo, state["cash"]))
        return state
    if command == "DELETE":
        if len(tokens) != 2:
            fail("ERR ARG_COUNT")
            return state
        if not is_word(tokens[1]):
            fail("ERR WORD")
            return state
        err = delete_product(state, tokens[1])
        if err:
            fail(err)
        else:
            print("OK DELETE id={0} products={1} cash={2}".format(
                tokens[1], len(state["products"]), state["cash"]))
        return state
    if command == "ADVANCE":
        if len(tokens) != 2:
            fail("ERR ARG_COUNT")
            return state
        days, err = parse_int(tokens[1], 1, MAX_DAYS)
        if err:
            fail(err)
            return state
        summary = advance_days(state, days)
        print("OK ADVANCE days={0} sold={1} revenue={2} fees={3} cash={4}".format(
            days, summary["sold"], summary["revenue"], summary["fees"], state["cash"]))
        return state
    if command == "UNDO":
        if len(tokens) > 2:
            fail("ERR ARG_COUNT")
            return state
        count = 1
        if len(tokens) == 2:
            count, err = parse_int(tokens[1], 1, MAX_HISTORY)
            if err:
                fail(err)
                return state
        err = undo_last(state, count)
        if err:
            fail(err)
        else:
            print("OK UNDO reverted={0} cash={1} products={2}".format(
                count, state["cash"], len(state["products"])))
        return state
    if command == "QUERY":
        lines, err = run_query(state, tokens[1:])
        if err:
            fail(err)
        else:
            for line in lines:
                print(line)
        return state
    fail("ERR UNKNOWN")
    return state


def main():
    state = empty_store()
    for raw in sys.stdin:
        tokens = split_line(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                break
            fail("ERR ARG_COUNT")
            continue
        state = run_command(tokens, state)
    return 0


if __name__ == "__main__":
    sys.exit(main())
