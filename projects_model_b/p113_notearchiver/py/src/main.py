"""Command table router and deterministic stdin -> stdout loop."""

import sys

from domain import MAX_WORDS, note_line, status_of, tag_text
from journal import Journal
from lexer import decode_ident, decode_int, decode_tags, parse_line
from metrics import header, summarize
from ops import OperationEngine
from registry import Registry
from search import MAX_LIMIT, ORDERS, SORT_KEYS, Query, order_notes, rank, scan


def handle_filter(engine, req):
    allowed = ("book", "status", "tag", "min", "max", "sort", "order", "limit")
    for key in req.keys:
        if key not in allowed:
            return ["ERR KEY"]
    query = Query()
    if "book" in req.pairs:
        query.book = decode_ident(req.pairs["book"])
        if query.book is None:
            return ["ERR ARG"]
    if "status" in req.pairs:
        query.status = status_of(req.pairs["status"])
        if query.status is None:
            return ["ERR ARG"]
    if "tag" in req.pairs:
        query.tags = decode_tags(req.pairs["tag"])
        if query.tags is None:
            return ["ERR ARG"]
    if "min" in req.pairs:
        query.min_words = decode_int(req.pairs["min"], 0, MAX_WORDS)
        if query.min_words is None:
            return ["ERR ARG"]
    if "max" in req.pairs:
        query.max_words = decode_int(req.pairs["max"], 0, MAX_WORDS)
        if query.max_words is None:
            return ["ERR ARG"]
    if "sort" in req.pairs:
        query.sort = req.pairs["sort"].lower()
        if query.sort not in SORT_KEYS:
            return ["ERR ARG"]
    if "order" in req.pairs:
        query.order = req.pairs["order"].lower()
        if query.order not in ORDERS:
            return ["ERR ARG"]
    if "limit" in req.pairs:
        query.limit = decode_int(req.pairs["limit"], 1, MAX_LIMIT)
        if query.limit is None:
            return ["ERR ARG"]
    matched = scan(engine.registry.all_notes(), query)
    ordered = order_notes(matched, query.sort, query.order == "desc")
    shown = ordered[:query.limit]
    stats = summarize(matched)
    lines = [header("FILTER", [
        ("count", len(matched)), ("shown", len(shown)),
        ("mean", stats["mean"]), ("median", stats["median"]),
        ("p90", stats["p90"]),
    ])]
    for note in shown:
        lines.append(note_line(note))
    return lines


def handle_leaderboard(engine, req):
    for key in req.keys:
        if key not in ("k", "book", "status"):
            return ["ERR KEY"]
    if "k" not in req.pairs:
        return ["ERR ARG"]
    count = decode_int(req.pairs["k"], 1, MAX_LIMIT)
    if count is None:
        return ["ERR ARG"]
    query = Query()
    if "book" in req.pairs:
        query.book = decode_ident(req.pairs["book"])
        if query.book is None:
            return ["ERR ARG"]
    if "status" in req.pairs:
        query.status = status_of(req.pairs["status"])
        if query.status is None:
            return ["ERR ARG"]
    candidates = scan(engine.registry.all_notes(), query)
    stats = summarize(candidates)
    picks = rank(candidates, count)
    lines = [header("LEADERBOARD", [
        ("count", len(picks)), ("scanned", len(candidates)),
        ("mean", stats["mean"]), ("median", stats["median"]),
        ("p90", stats["p90"]),
    ])]
    for index, note in enumerate(picks, 1):
        lines.append("RANK %d id=%s words=%d tags=%s" % (
            index, note.nid, note.words, tag_text(note)))
    return lines


def dispatch(engine, req):
    """Route a parsed request to its handler, defaulting to ERR CMD."""
    if req.verb == "REGISTER":
        return engine.register(req)
    if req.verb == "UPDATE":
        return engine.update(req)
    if req.verb == "ARCHIVE":
        return engine.archive(req)
    if req.verb == "RESTORE":
        return engine.restore(req)
    if req.verb == "ROLLBACK":
        return engine.rollback(req)
    if req.verb == "FILTER":
        return handle_filter(engine, req)
    if req.verb == "LEADERBOARD":
        return handle_leaderboard(engine, req)
    return ["ERR CMD"]


def run(stream):
    """Consume lines until EOF or an EXIT/QUIT verb."""
    engine = OperationEngine(Registry(), Journal())
    for raw in stream:
        text = raw.rstrip("\n")
        if not text.strip():
            continue
        request, error = parse_line(text)
        if error is not None:
            print(error)
            continue
        if request.verb in ("EXIT", "QUIT"):
            return 0
        for line in dispatch(engine, request):
            print(line)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
