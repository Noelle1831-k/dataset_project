"""Command router and stdin -> stdout execution loop."""
import sys

from analytics import format_report, format_stats
from history import History
from mutations import Mutator
from parser import (
    NUMERIC_FIELDS, is_blank, normalize_field, parse_bounded, split_fields,
    valid_ident,
)
from query import filter_by_score, format_mod, scan_range
from ranking import rank_items, rank_line, recommendations
from store import Store

CAP_LIMIT = 256


def resolve_field(token: str):
    if token == "score":
        return "score"
    return normalize_field(token)


def cmd_list(store: Store, args) -> list:
    if len(args) < 1 or len(args) > 2:
        return ["ERR SYNTAX"]
    min_score = parse_bounded(args[0], 0, 10000)
    if min_score is None:
        return ["ERR BAD_ARG"]
    limit = CAP_LIMIT
    if len(args) == 2:
        limit = parse_bounded(args[1], 1, CAP_LIMIT)
        if limit is None:
            return ["ERR BAD_ARG"]
    chosen = rank_items(filter_by_score(store.all_items(), min_score), limit)
    lines = ["LIST %d" % len(chosen)]
    for item in chosen:
        lines.append(format_mod(item))
    return lines


def cmd_rank(store: Store, args) -> list:
    if len(args) != 1:
        return ["ERR SYNTAX"]
    limit = parse_bounded(args[0], 1, CAP_LIMIT)
    if limit is None:
        return ["ERR BAD_ARG"]
    chosen = rank_items(store.all_items(), limit)
    lines = ["RANK %d" % len(chosen)]
    position = 1
    for item in chosen:
        lines.append(rank_line(position, item))
        position += 1
    return lines


def cmd_stats(store: Store, args) -> list:
    if len(args) != 1:
        return ["ERR SYNTAX"]
    field = resolve_field(args[0])
    if field is None or field not in NUMERIC_FIELDS:
        return ["ERR BAD_ARG"]
    return [format_stats(field, store.all_items())]


def cmd_scan(store: Store, args) -> list:
    if len(args) != 3:
        return ["ERR SYNTAX"]
    field = resolve_field(args[0])
    if field is None or field not in NUMERIC_FIELDS:
        return ["ERR BAD_ARG"]
    low = parse_bounded(args[1], 0, 10000)
    high = parse_bounded(args[2], 0, 10000)
    if low is None or high is None or low > high:
        return ["ERR BAD_ARG"]
    hits = scan_range(store.all_items(), field, low, high)
    lines = ["SCAN %d" % len(hits)]
    for item in hits:
        lines.append(format_mod(item))
    return lines


def cmd_recommend(store: Store, args) -> list:
    if len(args) != 1:
        return ["ERR SYNTAX"]
    ident = args[0]
    if not valid_ident(ident):
        return ["ERR BAD_ARG"]
    item = store.get(ident)
    if item is None:
        return ["ERR NO_ENTITY"]
    tips = recommendations(item)
    lines = ["RECOMMEND %s %d" % (ident, len(tips))]
    for action, gain in tips:
        lines.append("- %s gain=%d" % (action, gain))
    return lines


def dispatch(store: Store, mutator: Mutator, tokens) -> list:
    cmd = tokens[0].upper()
    args = tokens[1:]
    if cmd == "ADD":
        return [mutator.add(args)]
    if cmd == "UPDATE":
        return [mutator.update(args)]
    if cmd == "DEL" or cmd == "REMOVE":
        return [mutator.delete(args)]
    if cmd == "UNDO":
        return [mutator.undo(args)]
    if cmd == "SHOW":
        if len(args) != 1:
            return ["ERR SYNTAX"]
        item = store.get(args[0])
        if item is None:
            return ["ERR NO_ENTITY"]
        return [format_mod(item)]
    if cmd == "LIST":
        return cmd_list(store, args)
    if cmd == "RANK":
        return cmd_rank(store, args)
    if cmd == "STATS":
        return cmd_stats(store, args)
    if cmd == "SCAN":
        return cmd_scan(store, args)
    if cmd == "RECOMMEND":
        return cmd_recommend(store, args)
    if cmd == "REPORT":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return [format_report(store.all_items())]
    return ["ERR SYNTAX"]


def main() -> int:
    store = Store()
    mutator = Mutator(store, History())
    for raw_line in sys.stdin:
        if is_blank(raw_line):
            continue
        tokens = split_fields(raw_line)
        if tokens[0].upper() == "QUIT":
            break
        for line in dispatch(store, mutator, tokens):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
