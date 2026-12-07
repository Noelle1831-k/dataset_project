#!/usr/bin/env python3
"""Branching REPORT router and stdin-to-stdout campaign loop."""
import sys
from lexer import ParseError, tokenize
from metrics import render_rank, render_row, render_territory, stats_line
from ops import OperationEngine
from search import filter_rows, rank_rows


def dispatch(engine, verb, pairs):
    """Route one parsed line to an operation or report projection."""
    handlers = {"INIT": engine.init, "REGISTER": engine.register,
                "UPDATE": engine.update, "ADVANCE": engine.advance,
                "REMOVE": engine.remove, "ROLLBACK": engine.rollback}
    if verb in handlers:
        return [handlers[verb](pairs)]
    if verb != "REPORT":
        raise ParseError("CMD")
    scope = pairs.get("scope")
    rest = {key: value for key, value in pairs.items() if key != "scope"}
    if scope == "state" and not rest:
        return [f"STATE name={engine.name} round={engine.round} "
                f"count={engine.registry.count()} history={engine.journal.size()}"]
    if scope == "inspect":
        if set(rest) - {"id"} or "id" not in rest:
            raise ParseError("ARG")
        item = engine.registry.get(rest["id"])
        if item is None:
            raise ParseError("NOTFOUND")
        return [render_territory(item)]
    if scope == "filter":
        rows = filter_rows(engine.registry.all(), rest)
        return [f"FILTER count={len(rows)}"] + [render_row(item) for item in rows]
    if scope == "rank":
        rows = rank_rows(engine.registry.all(), rest)
        return [f"RANK count={len(rows)}"] + [render_rank(pos, item)
                                             for pos, item in enumerate(rows, 1)]
    if scope == "stats" and not rest:
        return [stats_line(engine.registry.all())]
    raise ParseError("ARG")


def main():
    """Read commands until EOF/EXIT, recovering from every protocol error."""
    engine = OperationEngine()
    for raw in sys.stdin:
        if not raw.strip():
            continue
        try:
            verb, pairs = tokenize(raw)
            if verb in ("EXIT", "QUIT"):
                if pairs:
                    raise ParseError("ARG")
                return 0
            for line in dispatch(engine, verb, pairs):
                print(line)
        except ParseError as error:
            print(f"ERR {error.code}")
        except Exception:
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    sys.exit(main())
