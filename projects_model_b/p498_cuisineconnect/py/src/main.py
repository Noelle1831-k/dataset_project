"""stdin-to-stdout line protocol router."""
import sys
from domain import DomainError
from journal import JournalLog
from lexer import LexError, parse_int, reject_unknown, tokenize
import metrics
from ops import OperationEngine
from registry import Registry
import search

MUTATIONS = {"REGISTER": "register", "ORDER": "order", "MODIFY": "modify",
             "CANCEL": "cancel", "ROLLBACK": "rollback"}


def dispatch(engine, command, args):
    """Route one normalized command to its operation family."""
    if command in MUTATIONS:
        return getattr(engine, MUTATIONS[command])(args)
    reject_unknown(args, {"type", "id", "rest", "tag", "maxprice", "minprep",
                          "sort", "order", "top", "status", "mode"})
    if command == "FILTER":
        kind = args.get("type", "dish").lower()
        if kind not in ("dish", "order"):
            raise LexError("BAD_CHOICE", "type")
        if kind == "dish":
            rows = search.filter_dishes(engine.registry, args)
            lines = [metrics.render_dish(dish) for dish in rows]
        else:
            rows = search.filter_orders(engine.registry, args)
            lines = [metrics.render_order(order, engine.registry.dishes[order.did], total)
                     for order, total in rows]
        return lines + ["END count=" + str(len(rows))]
    if command == "REPORT":
        reject_unknown(args, {"top"})
        top = parse_int(args, "top", 1, 5, False, 3)
        return metrics.build_report(engine.registry, top)
    raise LexError("UNKNOWN_CMD", command)


def main():
    """Read commands until EOF or an explicit exit token."""
    engine = OperationEngine(Registry(), JournalLog())
    while True:
        line = sys.stdin.readline()
        if not line:
            break
        try:
            parsed = tokenize(line)
            if parsed is None:
                continue
            command, args = parsed
            if command in ("EXIT", "QUIT"):
                break
            for output in dispatch(engine, command, args):
                print(output)
        except (LexError, DomainError) as error:
            print("ERR " + error.code)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
