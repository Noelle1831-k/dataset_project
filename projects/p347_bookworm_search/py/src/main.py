"""Command router and stdin/stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def handle_search(lib, rest):
    fields = parser.split_fields(rest, 2)
    if fields is None:
        return parser.ERR_ARG_COUNT
    ok, error, text = parser.parse_query(fields[0].lower(), fields[1])
    if not ok:
        return error
    hits = query.search(lib, fields[0].lower(), text)
    lines = ["RESULT " + str(len(hits))]
    for book in ranking.rank_books(hits):
        lines.append(analytics.format_book(book))
    return "\n".join(lines)


def handle_top(lib, rest):
    if rest == "":
        return parser.ERR_ARG_COUNT
    if "|" in rest:
        fields = parser.split_fields(rest, 2)
        if fields is None:
            return parser.ERR_ARG_COUNT
    else:
        fields = [rest.strip()]
    code, limit = parser.parse_int(fields[0], 0, 100)
    if code == parser.BAD_RANGE:
        return parser.ERR_BAD_RANGE
    if code != parser.OK:
        return parser.ERR_BAD_VALUE
    tag = ""
    if len(fields) == 2:
        tag = fields[1].strip().lower()
        if not parser.valid_tag(tag):
            return parser.ERR_BAD_VALUE
    candidates = query.select_tag(lib, tag)
    if candidates is None:
        return parser.ERR_BAD_VALUE
    picked = ranking.top_books(candidates, limit)
    lines = ["RANK " + str(len(picked))]
    position = 1
    for book in picked:
        lines.append("RANK " + str(position) + "|" + book.id + "|" + str(ranking.score(book)))
        position += 1
    return "\n".join(lines)


def handle_stats(lib, rest):
    if rest == "":
        books = lib.all_books()
    else:
        tag = rest.strip().lower()
        if not parser.valid_tag(tag):
            return parser.ERR_BAD_VALUE
        books = query.filter_by_tag(lib, tag)
    return analytics.format_stats(analytics.compute_stats(books))


def dispatch(lib, hist, line):
    command, rest = parser.tokenize(line)
    if command is None:
        return False, ""
    if command == "QUIT":
        return True, ""
    if command == "ADD":
        ok, message = mutations.add_book(lib, hist, rest)
        return False, message
    if command == "UPDATE":
        ok, message = mutations.update_book(lib, hist, rest)
        return False, message
    if command == "DEL":
        ok, message = mutations.delete_book(lib, hist, rest)
        return False, message
    if command == "UNDO":
        if rest != "":
            return False, parser.ERR_ARG_COUNT
        ok, message = history.perform_undo(lib, hist)
        return False, message
    if command == "SEARCH":
        return False, handle_search(lib, rest)
    if command == "TOP":
        return False, handle_top(lib, rest)
    if command == "STATS":
        return False, handle_stats(lib, rest)
    return False, parser.ERR_SYNTAX


def main():
    lib = store.Store()
    hist = history.History()
    for raw in sys.stdin:
        quit_now, output = dispatch(lib, hist, raw)
        if quit_now:
            break
        if output != "":
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
