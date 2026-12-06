from analytics import format_summary, summarize
from history import ActionHistory
from mutations import add_transaction, apply_undo, delete_transaction, update_transaction
from parser import (
    parse_amount,
    parse_category,
    parse_date,
    parse_filter_category,
    parse_filter_type,
    parse_id,
    parse_positive,
    parse_type,
)
from query import ordered_selection
from ranking import top_categories
from store import LedgerStore


def emit(text):
    print(text)


def run_add(store, history, tokens):
    if len(tokens) != 6:
        return "ARGS"
    ident = parse_id(tokens[1])
    typ = parse_type(tokens[2])
    amount = parse_amount(tokens[3])
    category = parse_category(tokens[4])
    date = parse_date(tokens[5])
    status = add_transaction(store, history, ident, typ, amount, category, date)
    if status != "OK":
        return status
    emit(f"OK ADD {ident}")
    return ""


def run_update(store, history, tokens):
    if len(tokens) != 6:
        return "ARGS"
    ident = parse_id(tokens[1])
    typ = parse_type(tokens[2])
    amount = parse_amount(tokens[3])
    category = parse_category(tokens[4])
    date = parse_date(tokens[5])
    status = update_transaction(store, history, ident, typ, amount, category, date)
    if status != "OK":
        return status
    emit(f"OK UPDATE {ident}")
    return ""


def run_delete(store, history, tokens):
    if len(tokens) != 2:
        return "ARGS"
    ident = parse_id(tokens[1])
    status = delete_transaction(store, history, ident)
    if status != "OK":
        return status
    emit(f"OK DEL {ident}")
    return ""


def run_undo(store, history, tokens):
    if len(tokens) != 1:
        return "ARGS"
    result = apply_undo(store, history)
    if result is None:
        return "EMPTY_HISTORY"
    kind, ident = result
    emit(f"OK UNDO {kind} {ident}")
    return ""


def run_list(store, tokens):
    if len(tokens) != 5:
        return "ARGS"
    type_filter = parse_filter_type(tokens[1])
    category = parse_filter_category(tokens[2])
    start = parse_date(tokens[3])
    end = parse_date(tokens[4])
    if start > end:
        return "BAD_RANGE"
    selected = ordered_selection(store, type_filter, category, start, end)
    emit(f"LIST {len(selected)}")
    for item in selected:
        emit(f"{item['id']} {item['type']} {item['amount']} {item['category']} {item['date']}")
    return ""


def run_stats(store, tokens):
    if len(tokens) != 1:
        return "ARGS"
    emit(format_summary(summarize(store)))
    return ""


def run_top(store, tokens):
    if len(tokens) != 2:
        return "ARGS"
    limit = parse_positive(tokens[1], "BAD_K")
    rows = top_categories(store, limit)
    emit(f"TOP {len(rows)}")
    for row in rows:
        emit(f"{row['category']} {row['net']} {row['income']} {row['expense']} {row['count']}")
    return ""


def dispatch(store, history, tokens):
    command = tokens[0]
    try:
        if command == "ADD":
            return run_add(store, history, tokens)
        if command == "UPDATE":
            return run_update(store, history, tokens)
        if command == "DEL":
            return run_delete(store, history, tokens)
        if command == "UNDO":
            return run_undo(store, history, tokens)
        if command == "LIST":
            return run_list(store, tokens)
        if command == "STATS":
            return run_stats(store, tokens)
        if command == "TOP":
            return run_top(store, tokens)
        return "UNKNOWN_CMD"
    except ValueError as error:
        return str(error)


def main():
    store = LedgerStore()
    history = ActionHistory()
    while True:
        try:
            line = input()
        except EOFError:
            break
        tokens = line.strip().split()
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                break
            emit("ERR ARGS")
            continue
        status = dispatch(store, history, tokens)
        if status != "":
            emit(f"ERR {status}")


if __name__ == "__main__":
    main()
