"""CLI command table and stdin-to-stdout protocol loop."""
import sys

from domain import CATEGORIES
from journal import JournalLog
from lexer import LexError, check_keys, parse_uint, parse_word
from metrics import palette_stats, render_detail, render_filter, render_rank
from ops import OperationEngine
from registry import Registry
from search import filter_palettes, rank_palettes, sort_colors

REGISTRY = Registry()
JOURNAL = JournalLog()
ENGINE = OperationEngine(REGISTRY, JOURNAL)


def handle_report(opts):
    """Validate and execute one of the three report modes."""
    try:
        mode = opts.get("mode")
        if mode == "detail":
            check_keys(opts, ("mode", "id"))
            pid = parse_word(opts["id"], 12, True)
            palette = REGISTRY.get(pid)
            if palette is None:
                return ["ERR NOT_FOUND"]
            stats = palette_stats(palette)
            return render_detail(palette, stats, sort_colors(palette.colors))
        if mode == "filter":
            check_keys(opts, ("mode",), ("category", "sort", "limit"))
            category = opts.get("category", "all")
            if category != "all" and category not in CATEGORIES:
                return ["ERR BAD_ARG"]
            sort_key = opts.get("sort", "name")
            if sort_key not in ("name", "count", "balance", "contrast"):
                return ["ERR BAD_ARG"]
            limit = parse_uint(opts.get("limit", "5"), 1, 20)
            matched, rows = filter_palettes(REGISTRY, category, sort_key, limit)
            return render_filter(category, sort_key, matched, rows)
        if mode == "rank":
            check_keys(opts, ("mode",), ("metric", "limit"))
            metric = opts.get("metric", "count")
            if metric not in ("count", "contrast", "balance"):
                return ["ERR BAD_ARG"]
            limit = parse_uint(opts.get("limit", "5"), 1, 20)
            total, rows = rank_palettes(REGISTRY, metric, limit)
            return render_rank(metric, total, rows)
        return ["ERR BAD_ARG"]
    except LexError:
        return ["ERR BAD_ARG"]


def dispatch(verb, opts):
    """Route one decoded command to an operation or report handler."""
    routes = {
        "CREATE": ENGINE.create,
        "ADD": ENGINE.add,
        "UPDATE": ENGINE.update,
        "REMOVE": ENGINE.remove,
        "REORDER": ENGINE.reorder,
        "ROLLBACK": ENGINE.rollback,
    }
    if verb == "REPORT":
        return handle_report(opts)
    handler = routes.get(verb)
    if handler is None:
        return ["ERR UNKNOWN_CMD"]
    ok, message = handler(opts)
    return [message if ok else "ERR " + message]


def main():
    """Consume protocol lines until EOF or an explicit stop verb."""
    for raw in sys.stdin:
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        try:
            parsed = tokenize_line(line)
        except LexError:
            print("ERR SYNTAX")
            continue
        if parsed is None:
            continue
        verb, opts = parsed
        if verb in ("EXIT", "QUIT"):
            break
        for output in dispatch(verb, opts):
            print(output)
    return 0


def tokenize_line(line):
    """Local import wrapper keeps the tokenizer dependency explicit."""
    from lexer import tokenize
    return tokenize(line)


if __name__ == "__main__":
    sys.exit(main())
