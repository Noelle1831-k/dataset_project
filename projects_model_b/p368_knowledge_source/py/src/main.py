"""Command table, branch router, and stdin-to-stdout protocol loop."""

import sys

from domain import FIELDS, DomainError, check_text, coverage_bp
from journal import JournalLog
from lexer import LexError, decode_id, decode_int, parse_line, optional_keys, require_keys
from metrics import format_source, report_lines
from ops import OperationEngine
from registry import Repository
from search import search_sources

SORTS = ("id", "title", "category", "pages", "quality")
SEARCH_KEYS = ("category", "min_quality", "max_pages", "sort", "order", "limit")


def fail(code):
    return [f"ERR {code}"]


def handle(text, engine):
    verb, fields, error = parse_line(text)
    if error:
        return fail(error), False
    if not verb:
        return [], False
    if verb in ("EXIT", "QUIT"):
        if fields:
            return fail("ARG"), False
        return [], True
    try:
        if verb == "REGISTER":
            ident, title, category, pages_raw, quality_raw = require_keys(
                fields, ("id", "title", "category", "pages", "quality")
            )
            pages = decode_int(pages_raw, 1, 100000)
            quality = decode_int(quality_raw, 0, 1000)
            version = engine.register(decode_id(ident), title, category, pages, quality)
            return [f"OK id={decode_id(ident)} version={version}"], False
        if verb == "UPDATE":
            ident, field, value = require_keys(fields, ("id", "field", "value"))
            source = engine.registry.find(decode_id(ident))
            if source is None:
                raise DomainError("NOT_FOUND")
            version = engine.update(decode_id(ident), field.lower(), value, decode_int)
            return [f"OK id={decode_id(ident)} version={version}"], False
        if verb == "REMOVE":
            (ident,) = require_keys(fields, ("id",))
            version = engine.remove(decode_id(ident))
            return [f"OK id={decode_id(ident)} version={version}"], False
        if verb == "HIGHLIGHT":
            ident, start_raw, end_raw = require_keys(fields, ("id", "start", "end"))
            start = decode_int(start_raw, 0, 100000)
            end = decode_int(end_raw, 0, 100000)
            source, _version = engine.highlight(decode_id(ident), start, end)
            return [f"OK id={source.ident} highlights={len(source.spans)} "
                    f"coverage_bp={coverage_bp(source.spans, source.pages)}"], False
        if verb == "SEARCH":
            optional_keys(fields, SEARCH_KEYS)
            filters = {}
            if "category" in fields:
                filters["category"] = check_text(fields["category"], "category")
            if "min_quality" in fields:
                filters["min_quality"] = decode_int(fields["min_quality"], 0, 1000)
            if "max_pages" in fields:
                filters["max_pages"] = decode_int(fields["max_pages"], 1, 100000)
            sort_field = fields.get("sort", "id").lower()
            order = fields.get("order", "asc").lower()
            if sort_field not in SORTS or order not in ("asc", "desc"):
                raise LexError("ARG")
            limit = decode_int(fields["limit"], 1, 1000) if "limit" in fields else None
            found = search_sources(engine.registry.all(), filters, sort_field, order, limit)
            return [f"OK search={len(found)}"] + [format_source(item) for item in found], False
        if verb == "REPORT":
            require_keys(fields, ())
            return report_lines(engine.registry.all(), engine.registry.version), False
        if verb == "ROLLBACK":
            (steps_raw,) = require_keys(fields, ("steps",))
            steps = decode_int(steps_raw, 1, 100000)
            version, count = engine.rollback(steps)
            return [f"OK rollback={steps} version={version} records={count}"], False
        return fail("SYNTAX"), False
    except (LexError, DomainError) as problem:
        return fail(problem.code), False


def main():
    engine = OperationEngine(Repository(), JournalLog())
    for line in sys.stdin:
        output, stop = handle(line, engine)
        if output:
            sys.stdout.write("\n".join(output) + "\n")
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
