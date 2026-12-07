"""NoteSync+ stdin/stdout command router."""
import sys

import metrics
import search
from journal import JournalLog
from lexer import Fail, MAX_TOP, MAX_WORDS, parse_exact, parse_identifier
from lexer import parse_integer, parse_options, tokenize
from ops import OperationEngine
from registry import Registry

SORTS = {"words", "id", "version"}
ORDERS = {"asc", "desc"}


def _scalar(raw, low, high):
    return parse_integer(raw, low, high)


def handle_filter(tokens, registry):
    options = parse_options(tokens, {"owner", "tag", "min_words", "sort", "order", "top"})
    owner = parse_identifier(options["owner"], "ARG") if "owner" in options else None
    tag = parse_identifier(options["tag"], "ARG") if "tag" in options else None
    minimum = _scalar(options["min_words"], 0, MAX_WORDS) if "min_words" in options else None
    sort_key = options.get("sort", "words").lower()
    order = options.get("order", "desc").lower()
    if sort_key not in SORTS or order not in ORDERS:
        raise Fail("ARG")
    top = _scalar(options["top"], 1, MAX_TOP) if "top" in options else None
    rows = search.filter_notes(registry.active_notes(), owner, tag, minimum,
                               sort_key, order, top)
    return [metrics.format_filter(len(rows))] + [metrics.format_note(n) for n in rows]


def handle_report(tokens, registry, journal):
    options = parse_options(tokens, {"id", "top"})
    if "id" in options and "top" in options:
        raise Fail("ARG")
    active = registry.active_notes()
    counters = registry.counters()
    if "id" in options:
        note_id = parse_identifier(options["id"], "ARG")
        note = registry.lookup(note_id, include_deleted=True)
        revisions = journal.revisions(note_id)
        return [metrics.format_note(note)] + [metrics.format_history(r) for r in revisions]
    limit = _scalar(options["top"], 1, MAX_TOP) if "top" in options else 5
    ranks = metrics.format_ranks(search.owner_leaderboard(active, limit), limit)
    if "top" in options:
        return ranks
    return [metrics.format_stats(active, counters["deleted"])] + ranks


def dispatch(command, tokens, engine, registry, journal):
    if command == "CREATE":
        args = parse_exact(tokens, 4)
        note_id = parse_identifier(args[0])
        owner = parse_identifier(args[1])
        words = _scalar(args[2], 0, MAX_WORDS)
        tag = parse_identifier(args[3])
        return [engine.create(note_id, owner, words, tag)]
    if command == "EDIT":
        args = parse_exact(tokens, 3)
        note_id = parse_identifier(args[0])
        delta = _scalar(args[1], -MAX_WORDS, MAX_WORDS)
        actor = parse_identifier(args[2])
        return [engine.edit(note_id, delta, actor)]
    if command == "SHARE":
        args = parse_exact(tokens, 2)
        return [engine.share(parse_identifier(args[0]), parse_identifier(args[1]))]
    if command == "REMOVE":
        args = parse_exact(tokens, 1)
        return [engine.remove(parse_identifier(args[0]))]
    if command == "RESTORE":
        args = parse_exact(tokens, 2)
        return [engine.restore(parse_identifier(args[0]), _scalar(args[1], 1, MAX_WORDS))]
    if command == "FILTER":
        return handle_filter(tokens, registry)
    if command == "REPORT":
        return handle_report(tokens, registry, journal)
    raise Fail("SYNTAX")


def run():
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        parsed = tokenize(raw)
        if parsed is None:
            continue
        command, tokens = parsed
        if command in ("EXIT", "QUIT"):
            if tokens:
                print("ERR ARG")
                continue
            break
        try:
            for line in dispatch(command, tokens, engine, registry, journal):
                print(line)
        except Fail as failure:
            print("ERR " + failure.code)
        except Exception:
            print("ERR STATE")


if __name__ == "__main__":
    run()
