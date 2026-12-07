"""QuickStudy command router and stdin -> stdout engine loop."""

import sys

import domain
import journal
import lexer
import metrics
import ops
import registry
import search

ADD_KEYS = ("id", "title", "category", "pages", "rating", "minutes")
UPDATE_KEYS = ("id", "title", "category", "pages", "rating", "minutes")
FILTER_KEYS = ("category", "term", "min_rating", "max_rating",
               "min_minutes", "max_minutes")


def error_line(code):
    """Canonical error rendering."""
    return ["ERR " + domain.code_text(code)]


def optional_uint(pairs, key, low, high):
    """Return (valid, value) for an optional bounded integer argument."""
    if key not in pairs:
        return (True, None)
    value = lexer.parse_uint(pairs[key])
    if value is None or value < low or value > high:
        return (False, None)
    return (True, value)


def handle_add(engine, pairs):
    """Validate and register a new summary."""
    if lexer.unknown_keys(pairs, ADD_KEYS):
        return error_line(domain.ERR_ARG)
    for key in ADD_KEYS:
        if key not in pairs:
            return error_line(domain.ERR_ARG)
    if not domain.valid_id(pairs["id"]):
        return error_line(domain.ERR_ARG)
    if not domain.valid_word(pairs["title"], domain.TITLE_MAX, True):
        return error_line(domain.ERR_ARG)
    if not domain.valid_word(pairs["category"], domain.CATEGORY_MAX, False):
        return error_line(domain.ERR_ARG)
    pages = lexer.decode_uint(pairs, "pages", domain.PAGES_MIN, domain.PAGES_MAX)
    rating = lexer.decode_uint(pairs, "rating", domain.RATING_MIN, domain.RATING_MAX)
    minutes = lexer.decode_uint(pairs, "minutes", domain.MINUTES_MIN, domain.MINUTES_MAX)
    if pages is None or rating is None or minutes is None:
        return error_line(domain.ERR_ARG)
    summary = domain.Summary(pairs["id"], pairs["title"], pairs["category"],
                             pages, rating, minutes)
    code = engine.apply_add(summary)
    if code != domain.OK:
        return error_line(code)
    return ["OK added id=" + pairs["id"]]


def handle_update(engine, pairs):
    """Validate a partial patch and apply it."""
    if lexer.unknown_keys(pairs, UPDATE_KEYS) or "id" not in pairs:
        return error_line(domain.ERR_ARG)
    if not domain.valid_id(pairs["id"]):
        return error_line(domain.ERR_ARG)
    updates = {}
    if "title" in pairs:
        if not domain.valid_word(pairs["title"], domain.TITLE_MAX, True):
            return error_line(domain.ERR_ARG)
        updates["title"] = pairs["title"]
    if "category" in pairs:
        if not domain.valid_word(pairs["category"], domain.CATEGORY_MAX, False):
            return error_line(domain.ERR_ARG)
        updates["category"] = pairs["category"]
    for key, low, high in (("pages", domain.PAGES_MIN, domain.PAGES_MAX),
                           ("rating", domain.RATING_MIN, domain.RATING_MAX),
                           ("minutes", domain.MINUTES_MIN, domain.MINUTES_MAX)):
        if key in pairs:
            value = lexer.decode_uint(pairs, key, low, high)
            if value is None:
                return error_line(domain.ERR_ARG)
            updates[key] = value
    if not updates:
        return error_line(domain.ERR_ARG)
    code = engine.apply_update(pairs["id"], updates)
    if code != domain.OK:
        return error_line(code)
    return ["OK updated id=" + pairs["id"]]


def handle_remove(engine, pairs):
    """Remove one summary by identifier."""
    if lexer.unknown_keys(pairs, ("id",)) or "id" not in pairs:
        return error_line(domain.ERR_ARG)
    if not domain.valid_id(pairs["id"]):
        return error_line(domain.ERR_ARG)
    code = engine.apply_remove(pairs["id"])
    if code != domain.OK:
        return error_line(code)
    return ["OK removed id=" + pairs["id"]]


def handle_rollback(engine, pairs):
    """Undo the newest mutation."""
    if pairs:
        return error_line(domain.ERR_ARG)
    code, sid, op = engine.apply_rollback()
    if code != domain.OK:
        return error_line(code)
    return ["OK rollback id=%s op=%s" % (sid, op)]


def handle_filter(engine, pairs):
    """Scan the catalog and render matching rows plus a count."""
    if lexer.unknown_keys(pairs, FILTER_KEYS):
        return error_line(domain.ERR_ARG)
    criteria = {}
    if "category" in pairs:
        if not domain.valid_word(pairs["category"], domain.CATEGORY_MAX, False):
            return error_line(domain.ERR_ARG)
        criteria["category"] = pairs["category"]
    if "term" in pairs:
        if not domain.valid_word(pairs["term"], 24, False):
            return error_line(domain.ERR_ARG)
        criteria["term"] = pairs["term"]
    spans = (("min_rating", domain.RATING_MIN, domain.RATING_MAX),
             ("max_rating", domain.RATING_MIN, domain.RATING_MAX),
             ("min_minutes", domain.MINUTES_MIN, domain.MINUTES_MAX),
             ("max_minutes", domain.MINUTES_MIN, domain.MINUTES_MAX))
    for key, low, high in spans:
        good, value = optional_uint(pairs, key, low, high)
        if not good:
            return error_line(domain.ERR_ARG)
        if value is not None:
            criteria[key] = value
    if "min_rating" in criteria and "max_rating" in criteria:
        if criteria["min_rating"] > criteria["max_rating"]:
            return error_line(domain.ERR_ARG)
    if "min_minutes" in criteria and "max_minutes" in criteria:
        if criteria["min_minutes"] > criteria["max_minutes"]:
            return error_line(domain.ERR_ARG)
    rows = search.filter_records(engine.registry.records(), criteria)
    lines = []
    for record in rows:
        lines.append(metrics.format_row(record))
    lines.append("COUNT %d" % len(rows))
    return lines


def handle_leaderboard(engine, pairs):
    """Select and rank the top K summaries."""
    if lexer.unknown_keys(pairs, ("k", "category")) or "k" not in pairs:
        return error_line(domain.ERR_ARG)
    limit = lexer.decode_uint(pairs, "k", 1, 100)
    if limit is None:
        return error_line(domain.ERR_ARG)
    records = engine.registry.records()
    if "category" in pairs:
        if not domain.valid_word(pairs["category"], domain.CATEGORY_MAX, False):
            return error_line(domain.ERR_ARG)
        records = search.filter_records(records, {"category": pairs["category"]})
    top = search.leaderboard(records, limit)
    lines = []
    position = 0
    for record in top:
        position += 1
        lines.append(metrics.format_rank(position, record))
    lines.append("COUNT %d" % len(top))
    return lines


def handle_report(engine, pairs):
    """Aggregate the catalog, optionally restricted to one category."""
    if lexer.unknown_keys(pairs, ("category",)):
        return error_line(domain.ERR_ARG)
    records = engine.registry.records()
    if "category" in pairs:
        if not domain.valid_word(pairs["category"], domain.CATEGORY_MAX, False):
            return error_line(domain.ERR_ARG)
        records = search.filter_records(records, {"category": pairs["category"]})
    return [metrics.format_report(metrics.compute_report(records))]


def dispatch(engine, line):
    """Route one protocol line against the live engine; (lines, stop)."""
    words = lexer.split_words(line)
    if not words:
        return ([], False)
    command = words[0].upper()
    if command in ("EXIT", "QUIT"):
        return ([], True)
    pairs = lexer.parse_pairs(words[1:])
    if pairs is None:
        return (error_line(domain.ERR_SYNTAX), False)
    if command == "ADD":
        return (handle_add(engine, pairs), False)
    if command == "UPDATE":
        return (handle_update(engine, pairs), False)
    if command == "REMOVE":
        return (handle_remove(engine, pairs), False)
    if command == "ROLLBACK":
        return (handle_rollback(engine, pairs), False)
    if command == "FILTER":
        return (handle_filter(engine, pairs), False)
    if command == "LEADERBOARD":
        return (handle_leaderboard(engine, pairs), False)
    if command == "REPORT":
        return (handle_report(engine, pairs), False)
    return (error_line(domain.ERR_CMD), False)


def run():
    """Consume stdin lines and print responses until exit."""
    engine = ops.OperationEngine(registry.Registry(), journal.JournalLog())
    for raw in sys.stdin:
        lines, stop = dispatch(engine, raw)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run())
