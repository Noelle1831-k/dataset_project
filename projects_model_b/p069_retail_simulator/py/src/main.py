"""Table command router and stdin-to-stdout simulation loop."""

import sys

from domain import DomainError, equity_value
from lexer import (
    LexError,
    decode_nonnegative,
    decode_sku,
    parse_command,
    require_keys,
)
from metrics import calculate_kpis, render_filter, render_report
from ops import OperationEngine
from search import filter_products, parse_filter, top_products


def allow_only(fields, allowed):
    """Reject any field outside the command's small grammar."""
    for key in fields:
        if key not in allowed:
            raise LexError("ERR SYNTAX")


def handle_command(engine, command, fields):
    """Dispatch one parsed command and return rendered output lines."""
    if command == "INIT":
        require_keys(fields, ("capital", "reputation"))
        capital = decode_nonnegative(fields["capital"])
        reputation = decode_nonnegative(fields["reputation"])
        state = engine.initialize(capital, reputation)
        return [
            "OK INIT capital={} reputation={} tick={} products=0".format(
                state.capital, state.reputation, state.tick
            )
        ]
    if command == "OPEN":
        require_keys(fields, ("sku", "price", "cost", "stock"))
        sku = decode_sku(fields["sku"])
        price = decode_nonnegative(fields["price"])
        cost = decode_nonnegative(fields["cost"])
        stock = decode_nonnegative(fields["stock"])
        item = engine.open_product(sku, price, cost, stock)
        return [
            "OK OPEN sku={} price={} cost={} stock={} capital={} equity={}".format(
                item.sku,
                item.price,
                item.cost,
                item.stock,
                engine.state.capital,
                equity_value(engine.state),
            )
        ]
    if command == "UPDATE":
        allow_only(fields, ("sku", "price", "stock"))
        if "sku" not in fields:
            raise LexError("ERR SYNTAX")
        sku = decode_sku(fields["sku"])
        price = decode_nonnegative(fields["price"]) if "price" in fields else None
        stock = decode_nonnegative(fields["stock"]) if "stock" in fields else None
        item = engine.update_product(sku, price, stock)
        return [
            "OK UPDATE sku={} price={} stock={} capital={} equity={}".format(
                item.sku,
                item.price,
                item.stock,
                engine.state.capital,
                equity_value(engine.state),
            )
        ]
    if command == "STEP":
        require_keys(fields, ("ticks",))
        ticks = decode_nonnegative(fields["ticks"])
        result = engine.step(ticks)
        return [
            "OK STEP tick={} sold={} revenue={} margin={} stockouts={} "
            "reputation={} capital={}".format(
                engine.state.tick,
                result["sold"],
                result["revenue"],
                result["margin"],
                result["stockouts"],
                engine.state.reputation,
                engine.state.capital,
            )
        ]
    if command == "ROLLBACK":
        allow_only(fields, ("steps",))
        steps = decode_nonnegative(fields["steps"]) if "steps" in fields else 1
        state = engine.rollback(steps)
        return [
            "OK ROLLBACK steps={} tick={} products={} capital={}".format(
                steps, state.tick, len(state.products), state.capital
            )
        ]
    if command == "FILTER":
        engine.ensure_active()
        criteria = parse_filter(fields)
        matched, rows = filter_products(engine.state, criteria)
        return render_filter(matched, rows)
    if command == "REPORT":
        engine.ensure_active()
        allow_only(fields, ("top",))
        top = decode_nonnegative(fields["top"]) if "top" in fields else 3
        if top < 0 or top > 10:
            raise DomainError("ERR ARG")
        summary = engine.summarize()
        kpis = calculate_kpis(engine.state)
        ranked = top_products(engine.state, top)
        return render_report(summary, kpis, ranked)
    raise LexError("ERR SYNTAX")


def run():
    """Consume lines until EOF or an explicit exit and always return cleanly."""
    engine = OperationEngine()
    for raw in sys.stdin:
        if not raw.strip():
            continue
        try:
            command, fields = parse_command(raw)
            if command in ("EXIT", "QUIT"):
                break
            lines = handle_command(engine, command, fields)
            for line in lines:
                print(line)
        except (LexError, DomainError) as exc:
            print(exc.code)
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
