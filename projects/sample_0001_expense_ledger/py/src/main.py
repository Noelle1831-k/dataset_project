import sys
from analytics import compute_stats_lines, compute_summary_lines
from history import revert_last_action
from mutations import add_expense_entry, delete_expense_entry, set_category_budget
from parser import parse_pos_int, parse_range_bounds, tokenize_line, validate_arity
from query import list_category_items, query_amount_range
from ranking import query_top_categories
from store import LedgerStore


def dispatch_command(store: LedgerStore, tokens: list[str]) -> tuple[list[str], bool]:
    cmd = tokens[0]
    if cmd == "QUIT":
        if not validate_arity(tokens, 1):
            return ["ERR BAD_ARG"], False
        return [], True
    if cmd == "BUDGET":
        if not validate_arity(tokens, 3):
            return ["ERR BAD_ARG"], False
        cents = parse_pos_int(tokens[2])
        if cents is None:
            return ["ERR BAD_ARG"], False
        return set_category_budget(store, tokens[1], cents), False
    if cmd == "ADD":
        if not validate_arity(tokens, 4):
            return ["ERR BAD_ARG"], False
        cents = parse_pos_int(tokens[2])
        if cents is None:
            return ["ERR BAD_ARG"], False
        return add_expense_entry(store, tokens[1], cents, tokens[3]), False
    if cmd == "DEL":
        if not validate_arity(tokens, 2):
            return ["ERR BAD_ARG"], False
        eid = parse_pos_int(tokens[1])
        if eid is None:
            return ["ERR BAD_ARG"], False
        return delete_expense_entry(store, eid), False
    if cmd == "UNDO":
        if not validate_arity(tokens, 1):
            return ["ERR BAD_ARG"], False
        return revert_last_action(store), False
    if cmd == "RANGE":
        if not validate_arity(tokens, 3):
            return ["ERR BAD_ARG"], False
        bounds = parse_range_bounds(tokens[1], tokens[2])
        if bounds is None:
            return ["ERR BAD_ARG"], False
        return query_amount_range(store, bounds[0], bounds[1]), False
    if cmd == "STATS":
        if not validate_arity(tokens, 1):
            return ["ERR BAD_ARG"], False
        return compute_stats_lines(store), False
    if cmd == "SUMMARY":
        if not validate_arity(tokens, 1):
            return ["ERR BAD_ARG"], False
        return compute_summary_lines(store), False
    if cmd == "TOP":
        if not validate_arity(tokens, 2):
            return ["ERR BAD_ARG"], False
        k = parse_pos_int(tokens[1])
        if k is None:
            return ["ERR BAD_ARG"], False
        return query_top_categories(store, k), False
    if cmd == "LIST":
        if not validate_arity(tokens, 2):
            return ["ERR BAD_ARG"], False
        return list_category_items(store, tokens[1]), False
    return ["ERR INVALID_CMD"], False


def run_cli() -> None:
    store = LedgerStore()
    for raw in sys.stdin:
        tokens = tokenize_line(raw)
        if not tokens:
            continue
        lines, stop = dispatch_command(store, tokens)
        for line in lines:
            print(line)
        if stop:
            break


if __name__ == "__main__":
    run_cli()
