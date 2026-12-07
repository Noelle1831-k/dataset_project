"""Inventory Manager command table and stdin/stdout simulation loop."""

import sys

from domain import (DomainError, MAX_MONEY, MAX_UNITS, stock_status)
from lexer import LexError, parse_int, parse_request, validate_fields
from metrics import evaluate, report_line, service_score
from ops import OperationEngine
from search import filter_items, leaderboard


def item_line(prefix, item):
    """Render a compact inventory entity."""
    return ("%s sku=%s stock=%d cost=%d price=%d reorder=%d value=%d "
            "status=%s" % (prefix, item.sku, item.stock, item.unit_cost,
                           item.price, item.reorder, item.value(),
                           stock_status(item)))


def process(engine, line):
    """Handle one protocol line, returning (output_lines, should_stop)."""
    request = parse_request(line)
    if request is None:
        return [], False
    command, fields = request
    if command in ("EXIT", "QUIT"):
        validate_fields(fields, (), ())
        return [], True
    if command == "INIT":
        validate_fields(fields, ("capacity", "budget"), ("capacity", "budget"))
        capacity = parse_int(fields["capacity"], 0, MAX_UNITS)
        budget = parse_int(fields["budget"], 0, MAX_MONEY)
        engine.reset(capacity, budget)
        return ["OK INIT capacity=%d budget=%d" % (capacity, budget)], False
    if command == "ADD":
        allowed = ("sku", "price", "cost", "reorder")
        validate_fields(fields, allowed, allowed)
        price = parse_int(fields["price"], 0, MAX_MONEY)
        cost = parse_int(fields["cost"], 0, MAX_MONEY)
        reorder = parse_int(fields["reorder"], 0, MAX_UNITS)
        item = engine.add(fields["sku"], price, cost, reorder)
        return ["OK ADD sku=%s price=%d cost=%d reorder=%d" %
                (item.sku, item.price, item.unit_cost, item.reorder)], False
    if command == "RECEIVE":
        validate_fields(fields, ("sku", "qty", "unit_cost"), ("sku", "qty"))
        qty = parse_int(fields["qty"], 1, MAX_UNITS)
        incoming = None
        if "unit_cost" in fields:
            incoming = parse_int(fields["unit_cost"], 0, MAX_MONEY)
        item = engine.receive(fields["sku"], qty, incoming)
        return ["OK RECEIVE sku=%s qty=%d stock=%d unit_cost=%d cash=%d" %
                (item.sku, qty, item.stock, item.unit_cost,
                 engine.state.cash)], False
    if command == "SELL":
        validate_fields(fields, ("sku", "qty", "price"), ("sku", "qty"))
        qty = parse_int(fields["qty"], 1, MAX_UNITS)
        sale_price = None
        if "price" in fields:
            sale_price = parse_int(fields["price"], 0, MAX_MONEY)
        item, filled, shortfall, earned = engine.sell(
            fields["sku"], qty, sale_price)
        return ["OK SELL sku=%s qty=%d sold=%d stock=%d revenue=%d stockout=%d" %
                (item.sku, qty, filled, item.stock, earned, shortfall)], False
    if command == "FILTER":
        validate_fields(fields, ("min_stock", "max_stock", "sort", "top"), ())
        low = parse_int(fields["min_stock"], 0, MAX_UNITS) \
            if "min_stock" in fields else 0
        high = parse_int(fields["max_stock"], 0, MAX_UNITS) \
            if "max_stock" in fields else MAX_UNITS
        if low > high:
            raise LexError("RANGE")
        sort_key = fields.get("sort", "sku")
        if sort_key not in ("stock", "value", "sku"):
            raise LexError("ARG")
        top = parse_int(fields["top"], 1, 1000) if "top" in fields else 1000
        engine.ensure_active()
        matches = filter_items(engine.registry, low, high, sort_key, top)
        lines = ["OK FILTER count=%d" % len(matches)]
        lines.extend(item_line("ITEM", item) for item in matches)
        return lines, False
    if command == "ROLLBACK":
        validate_fields(fields, ("steps",), ("steps",))
        steps = parse_int(fields["steps"], 1, 100000)
        remaining = engine.rollback(steps)
        return ["OK ROLLBACK steps=%d remaining=%d" % (steps, remaining)], False
    if command == "REPORT":
        validate_fields(fields, ("sku", "top"), ())
        if "sku" in fields and "top" in fields:
            raise LexError("ARG")
        engine.ensure_active()
        summary = evaluate(engine.registry, engine.state)
        lines = [report_line(summary)]
        if "sku" in fields:
            item = engine.registry.get(fields["sku"])
            lines.append("%s received=%d sold=%d stockouts=%d service_bps=%d" %
                         (item_line("SKU", item), item.received, item.sold,
                          item.stockouts, service_score(item)))
        elif "top" in fields:
            top = parse_int(fields["top"], 1, 1000)
            for rank, row in enumerate(leaderboard(engine.registry, top), 1):
                lines.append("RANK rank=%d sku=%s score=%d sold=%d "
                             "received=%d stock=%d" %
                             (rank, row[2], row[0], row[1], row[3].received,
                              row[3].stock))
        return lines, False
    raise LexError("COMMAND")


def run(stream):
    """Read protocol lines until EXIT, QUIT or EOF."""
    engine = OperationEngine()
    for raw in stream:
        try:
            lines, stop = process(engine, raw)
            for line in lines:
                print(line)
            if stop:
                return 0
        except (LexError, DomainError) as exc:
            print("ERR %s" % exc.code)
        except Exception:
            print("ERR STATE")
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
