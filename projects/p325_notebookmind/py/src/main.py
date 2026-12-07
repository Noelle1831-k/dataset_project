"""NotebookMind stdin/stdout command router."""

import sys

from parser import FIELDS, arg_count, is_token, parse_int, split_line, valid_kind, validate_field, validate_idea
from store import new_store
from mutations import do_create, do_delete, do_link, do_update
from history import undo_last
from ranking import format_rank, rank_page
from query import find_matches
from analytics import format_stats


def dispatch(store, command, tokens):
    if command == "CREATE":
        if not arg_count(tokens, 6):
            return ["ERR ARG"]
        idea_id = parse_int(tokens[0], 1, 9999)
        if idea_id is None:
            return ["ERR ARG"]
        if not validate_idea(tokens[1], tokens[2], tokens[3], tokens[4], tokens[5]):
            return ["ERR ARG"]
        return [do_create(store, idea_id, parse_int(tokens[1], 1, 999),
                          tokens[2], tokens[3], tokens[4],
                          parse_int(tokens[5], 1, 100))]
    if command == "UPDATE":
        if not arg_count(tokens, 3):
            return ["ERR ARG"]
        idea_id = parse_int(tokens[0], 1, 9999)
        if idea_id is None:
            return ["ERR ARG"]
        if tokens[1] not in FIELDS:
            return ["ERR FIELD"]
        if not validate_field(tokens[1], tokens[2]):
            return ["ERR ARG"]
        return [do_update(store, idea_id, tokens[1], tokens[2])]
    if command == "DELETE":
        if not arg_count(tokens, 1):
            return ["ERR ARG"]
        idea_id = parse_int(tokens[0], 1, 9999)
        if idea_id is None:
            return ["ERR ARG"]
        return [do_delete(store, idea_id)]
    if command == "LINK":
        if not arg_count(tokens, 3):
            return ["ERR ARG"]
        left = parse_int(tokens[0], 1, 9999)
        right = parse_int(tokens[1], 1, 9999)
        strength = parse_int(tokens[2], 1, 9)
        if left is None or right is None or strength is None:
            return ["ERR ARG"]
        return [do_link(store, left, right, strength)]
    if command == "UNDO":
        if tokens:
            return ["ERR ARG"]
        return [undo_last(store)]
    if command == "RANK":
        if not arg_count(tokens, 3):
            return ["ERR ARG"]
        page = parse_int(tokens[0], 1, 999)
        limit = parse_int(tokens[1], 1, 50)
        if page is None or limit is None:
            return ["ERR ARG"]
        if tokens[2] != "*" and not valid_kind(tokens[2]):
            return ["ERR ARG"]
        return format_rank(rank_page(store, page, limit, tokens[2]))
    if command == "FIND":
        if not arg_count(tokens, 2):
            return ["ERR ARG"]
        page = parse_int(tokens[0], 1, 999)
        if page is None or not is_token(tokens[1]):
            return ["ERR ARG"]
        matches = find_matches(store, page, tokens[1])
        lines = ["FIND %d" % len(matches)]
        for idea in matches:
            lines.append("ITEM %d %s" % (idea["id"], idea["label"]))
        return lines
    if command == "STATS":
        if not arg_count(tokens, 1):
            return ["ERR ARG"]
        page = 0 if tokens[0] == "*" else parse_int(tokens[0], 1, 999)
        if page is None:
            return ["ERR ARG"]
        return [format_stats(store, page)]
    return ["ERR CMD"]


def main():
    store = new_store()
    for line in sys.stdin:
        command, tokens = split_line(line)
        if command == "QUIT":
            break
        if not command:
            continue
        for output in dispatch(store, command, tokens):
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
