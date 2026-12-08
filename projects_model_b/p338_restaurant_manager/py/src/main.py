"""Command router and stdin-to-stdout line protocol."""
import sys
from lexer import tokenize, parse_pairs, only_keys, bounded, LexError
from journal import JournalLog
from ops import OperationEngine
import metrics


def report(engine, toks):
    """Render summary, stable top-K or a ranged filter."""
    game = engine.game
    if len(toks) == 1:
        return metrics.render_summary(game)
    mode = toks[1].upper()
    if mode == "TOP":
        pairs = parse_pairs(toks[2:])
        only_keys(pairs, ("n", "key"))
        key = pairs.get("key", "")
        limit = bounded(pairs, "n", 1, 10)
        return metrics.render_top(game.menu, key, limit)
    if mode == "FILTER":
        pairs = parse_pairs(toks[2:])
        only_keys(pairs, ("kind", "min", "max"))
        kind = pairs.get("kind", "")
        if kind == "menu":
            low = bounded(pairs, "min", 0, 1000)
            high = bounded(pairs, "max", 0, 1000)
        elif kind == "staff":
            low = bounded(pairs, "min", 0, 100)
            high = bounded(pairs, "max", 0, 100)
        else:
            raise LexError("BAD_ARG")
        return metrics.render_filter(game, kind, low, high)
    raise LexError("BAD_ARG")


def main():
    """Read commands until EXIT, QUIT or EOF."""
    engine = OperationEngine()
    journal = JournalLog()
    for raw in sys.stdin:
        try:
            toks = tokenize(raw)
            if not toks:
                continue
            command = toks[0].upper()
            if command in ("EXIT", "QUIT"):
                return 0
            if command == "REPORT":
                line = report(engine, toks)
            else:
                line = engine.handle(toks, journal)
            if line:
                print(line)
        except LexError as err:
            print("ERR %s" % err.code)
        except Exception:
            print("ERR SYNTAX")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
