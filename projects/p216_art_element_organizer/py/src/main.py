"""Command router and stdin-to-stdout loop for the art element organizer."""

import sys

from analytics import stats_lines
from history import can_undo, capture, push, undo
from mutations import add_asset, attach_tag, remove_asset, update_asset
from parser import parse_asset_fields, parse_integer, tokenize, valid_identifier
from query import filter_assets
from ranking import rank_lines
from store import Store


def list_lines(store, category, tag):
    selected = filter_assets(store, category, tag)
    lines = ["OK LIST %d" % len(selected)]
    for asset in selected:
        labels = ",".join(asset.tags) if asset.tags else "-"
        lines.append("ASSET %s %s %d %s" % (asset.asset_id, asset.category, asset.weight, labels))
    return lines


def mutation_response(store, stack, action, fields):
    snapshot = capture(store)
    success, message = action(*fields)
    if success:
        push(stack, snapshot)
        return message
    return message


def execute(store, stack, line):
    tokens = tokenize(line)
    if not tokens:
        return None
    command = tokens[0].upper()
    if command == "QUIT":
        return "QUIT"
    args = tokens[1:]
    if command == "ADD":
        fields, error = parse_asset_fields(args, 1)
        if error is not None:
            return "ERR " + error
        return mutation_response(store, stack, add_asset, (store,) + fields)
    if command == "UPDATE":
        fields, error = parse_asset_fields(args, 0)
        if error is not None:
            return "ERR " + error
        return mutation_response(store, stack, update_asset, (store,) + fields)
    if command == "TAG":
        if len(args) != 2:
            return "ERR ARGS"
        asset_id, tag = args
        if not valid_identifier(asset_id, 32) or not valid_identifier(tag, 16):
            return "ERR INPUT"
        return mutation_response(store, stack, attach_tag, (store, asset_id, tag))
    if command == "REMOVE":
        if len(args) != 1:
            return "ERR ARGS"
        if not valid_identifier(args[0], 32):
            return "ERR INPUT"
        return mutation_response(store, stack, remove_asset, (store, args[0]))
    if command == "LIST":
        if len(args) > 2:
            return "ERR ARGS"
        category = args[0] if len(args) >= 1 else "*"
        tag = args[1] if len(args) >= 2 else "*"
        if category != "*" and not valid_identifier(category, 16):
            return "ERR INPUT"
        if tag != "*" and not valid_identifier(tag, 16):
            return "ERR INPUT"
        return "\n".join(list_lines(store, category, tag))
    if command == "RANK":
        if len(args) < 1 or len(args) > 2:
            return "ERR ARGS"
        limit = parse_integer(args[0])
        if limit is None:
            return "ERR WEIGHT"
        if limit < 0 or limit > 10000:
            return "ERR RANGE"
        tag = args[1] if len(args) == 2 else "*"
        if tag != "*" and not valid_identifier(tag, 16):
            return "ERR INPUT"
        return "\n".join(rank_lines(store, limit, tag))
    if command == "STATS":
        if len(args) > 1:
            return "ERR ARGS"
        category = args[0] if args else "*"
        if category != "*" and not valid_identifier(category, 16):
            return "ERR INPUT"
        return "\n".join(stats_lines(store, category))
    if command == "UNDO":
        if args:
            return "ERR ARGS"
        if not can_undo(stack):
            return "ERR NO_UNDO"
        success, message = undo(store, stack)
        return message
    return "ERR UNKNOWN_CMD"


def main():
    store = Store()
    stack = []
    for raw in sys.stdin:
        response = execute(store, stack, raw)
        if response == "QUIT":
            break
        if response is not None:
            print(response)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
