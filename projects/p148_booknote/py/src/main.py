"""stdin -> stdout router for the BookNote line protocol."""

import sys

import analytics
import mutations
import parser
import query
import ranking
import store as store_module


def dispatch(engine, tokens):
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "BOOK":
        return mutations.handle_book(engine, args)
    if command == "NOTE":
        return mutations.handle_note(engine, args)
    if command == "REVISE":
        return mutations.handle_revise(engine, args)
    if command == "DEL":
        return mutations.handle_del(engine, args)
    if command == "UNDO":
        return mutations.handle_undo(engine, args)
    if command == "LIST":
        return list_command(engine, args)
    if command == "SEARCH":
        return search_command(engine, args)
    if command == "RANK":
        return rank_command(engine, args)
    if command == "STATS":
        return stats_command(engine, args)
    if command == "TOPS":
        return tops_command(engine, args)
    if command == "QUIT":
        return None
    return ["ERR UNKNOWN_CMD"]


def list_command(engine, args):
    if len(args) != 1:
        return ["ERR ARG_COUNT"]
    try:
        bid = parser.require_id(args[0])
    except parser.ParseError as exc:
        return ["ERR " + exc.code]
    return query.list_notes(engine, bid)


def search_command(engine, args):
    if len(args) != 2:
        return ["ERR ARG_COUNT"]
    try:
        bid = parser.require_id(args[0])
        prefix = parser.require_token(args[1])
    except parser.ParseError as exc:
        return ["ERR " + exc.code]
    return query.search_notes(engine, bid, prefix)


def rank_command(engine, args):
    if len(args) != 2:
        return ["ERR ARG_COUNT"]
    try:
        bid = parser.require_id(args[0])
        k = parser.parse_uint(args[1], 1, store_module.MAX_UNDO, "BAD_NUM")
    except parser.ParseError as exc:
        return ["ERR " + exc.code]
    return ranking.rank_notes(engine, bid, k)


def stats_command(engine, args):
    if len(args) != 1:
        return ["ERR ARG_COUNT"]
    try:
        bid = parser.require_id(args[0])
    except parser.ParseError as exc:
        return ["ERR " + exc.code]
    return analytics.stats_line(engine, bid)


def tops_command(engine, args):
    if len(args) != 1:
        return ["ERR ARG_COUNT"]
    try:
        k = parser.parse_uint(args[0], 1, store_module.MAX_UNDO, "BAD_NUM")
    except parser.ParseError as exc:
        return ["ERR " + exc.code]
    return ranking.top_books(engine, k)


def run(lines):
    engine = store_module.Store()
    out = []
    for line in lines:
        tokens = line.split()
        if not tokens:
            continue
        result = dispatch(engine, tokens)
        if result is None:
            break
        for text in result:
            out.append(text)
    return out


def main():
    data = sys.stdin.read()
    for text in run(data.splitlines()):
        print(text)


if __name__ == "__main__":
    main()
