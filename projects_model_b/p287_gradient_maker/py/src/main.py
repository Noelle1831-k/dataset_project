"""Table-driven command router and stdin -> stdout CLI loop."""
import os
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import lexer
import metrics
import ops
import search
from journal import Journal
from lexer import LexError
from registry import Registry

EXIT_WORDS = ("EXIT", "QUIT")
SCHEMAS = {
    "DEFINE": ("id", "type", "angle"),
    "STOP": ("id", "at", "color", "alpha"),
    "UPDATE": ("id", "type", "angle", "opacity"),
    "REMOVE": ("id",),
    "SAMPLE": ("id", "at"),
    "ROLLBACK": ("n",),
}


def build_router(engine):
    """Map command keywords to bound engine handlers."""
    return {
        "DEFINE": engine.define,
        "STOP": engine.stop,
        "UPDATE": engine.update,
        "REMOVE": engine.remove,
        "SAMPLE": engine.sample,
        "ROLLBACK": engine.rollback,
    }


def dispatch(state, keyword, tokens):
    """Route one tokenized line; None signals an orderly exit."""
    if keyword in EXIT_WORDS:
        return None
    if keyword == "FILTER":
        fields = lexer.parse_fields(tokens, search.FILTER_KEYS)
        query = search.parse_query(fields)
        rows = search.apply(state["registry"], query)
        if query["mode"] == "stats":
            return [metrics.render_stats(rows)]
        return metrics.render_rows(rows)
    handler = state["router"].get(keyword)
    if handler is None:
        raise LexError("BAD_CMD")
    fields = lexer.parse_fields(tokens, SCHEMAS[keyword])
    return [handler(fields)]


def main():
    registry = Registry()
    journal = Journal(registry)
    engine = ops.Engine(registry, journal)
    state = {"registry": registry, "router": build_router(engine)}
    for raw in sys.stdin:
        keyword, tokens = lexer.split_line(raw)
        if not keyword:
            continue
        try:
            lines = dispatch(state, keyword, tokens)
        except LexError as error:
            print("ERR " + error.code)
            continue
        if lines is None:
            break
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
