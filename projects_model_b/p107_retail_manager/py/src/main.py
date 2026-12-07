"""Retail Manager stdin/stdout router and line-oriented CLI loop."""

import sys

import metrics
import search
from domain import DomainError
from lexer import LexError, decode_choice, decode_int, decode_optional_int, parse_line, validate_keys
from ops import OperationEngine

ENGINE = OperationEngine()
STATE_COMMANDS = {"STOCK", "TICK", "FILTER", "ROLLBACK", "REPORT"}


def handle_filter(args):
    """Validate optional filter keys and scan the current catalog."""
    optional = ["min_price", "max_price", "sort", "order", "limit"]
    validate_keys(args, [], optional)
    minimum = decode_optional_int(args, "min_price", 0, 0, 100000)
    maximum = decode_optional_int(args, "max_price", 100000, 0, 100000)
    if minimum > maximum:
        raise DomainError("RANGE")
    sort_key = decode_choice(args, "sort", {"price", "stock", "sold", "sku"}, "sku")
    order = decode_choice(args, "order", {"asc", "desc"}, "asc")
    limit = decode_optional_int(args, "limit", 10, 1, 50)
    count, rows = search.scan_catalog(
        ENGINE.registry.products(), ENGINE.state.sold_by_sku,
        minimum, maximum, sort_key, order, limit)
    return metrics.render_filter(rows, count), False


def dispatch(command):
    """Validate and execute one parsed command."""
    name, args = command.name, command.args
    if name == "EXIT":
        validate_keys(args, [], [])
        return ["BYE"], True
    if name == "INIT":
        validate_keys(args, ["cash", "capacity", "staff"], [])
        cash = decode_int(args, "cash", 0, 1000000000)
        capacity = decode_int(args, "capacity", 1, 100000)
        staff = decode_int(args, "staff", 0, 100)
        return [ENGINE.initialize(cash, capacity, staff)], False
    if name not in STATE_COMMANDS:
        raise LexError("SYNTAX")
    ENGINE.require_ready()
    if name == "STOCK":
        validate_keys(args, ["sku", "qty", "cost", "price"], [])
        sku = args["sku"]
        qty = decode_int(args, "qty", 1, 10000)
        cost = decode_int(args, "cost", 0, 100000)
        price = decode_int(args, "price", 1, 100000)
        return [ENGINE.stock(sku, qty, cost, price)], False
    if name == "TICK":
        validate_keys(args, ["demand", "staff", "marketing"], [])
        demand = decode_int(args, "demand", 0, 10000)
        staff = decode_int(args, "staff", 0, 100)
        marketing = decode_int(args, "marketing", 0, 10000)
        return ENGINE.tick(demand, staff, marketing), False
    if name == "FILTER":
        return handle_filter(args)
    if name == "ROLLBACK":
        validate_keys(args, ["steps"], [])
        steps = decode_int(args, "steps", 1, 1000)
        return [ENGINE.rollback(steps)], False
    if name == "REPORT":
        validate_keys(args, [], [])
        return [metrics.render_report(ENGINE.state, ENGINE.registry)], False
    raise LexError("SYNTAX")


def main():
    """Consume stdin until EOF or EXIT, always exiting cleanly."""
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            lines, stop = dispatch(parse_line(line))
            for output in lines:
                print(output)
            if stop:
                return
        except (LexError, DomainError) as error:
            print("ERR %s" % error.code)
        except Exception:
            print("ERR INTERNAL")
    return


if __name__ == "__main__":
    main()
