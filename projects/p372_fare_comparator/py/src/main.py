import sys
import parser
import mutations
import history
import ranking
import analytics


def print_error(code):
    print("ERR " + code)


def handle_compare(store, tokens):
    if len(tokens) < 2:
        print_error("ARGS")
        return
    parsed, error = parser.split_compare(tokens)
    if error is not None:
        print_error(error)
        return
    rows, error = ranking.compare(store, parsed["trip_id"], parsed["mode"], parsed["limit"])
    if error is not None:
        print_error(error)
        return
    print("COUNT " + str(len(rows)))
    ranks = ranking.ranks_with_ties(rows)
    for rank, row in zip(ranks, rows):
        print("RANK " + str(rank) + " " + row["id"] + " " + row["mode"] + " " + str(row["total"]))
    best = ranking.best_row(rows)
    if best is not None:
        print("BEST " + best["id"] + " " + str(best["total"]))


def handle_stats(store, tokens):
    mode, error = query_stats_mode(tokens)
    if error is not None:
        print_error(error)
        return
    stats = analytics.summarize(store, mode)
    for line in analytics.format_stats(stats):
        print(line)


def query_stats_mode(tokens):
    import query
    return query.parse_stats_mode(tokens)


def handle_undo(store, undo, tokens):
    steps, error = history.parse_undo(tokens)
    if error is not None:
        print_error(error)
        return
    error = undo.undo(store, steps)
    if error is not None:
        print_error(error)
        return
    print("OK UNDO " + str(steps))


def dispatch(store, undo, tokens):
    command = tokens[0].upper()
    if command == "ADD":
        error = mutations.add_plan(store, undo, tokens)
        print_error(error) if error else print("OK ADD " + tokens[1])
    elif command == "UPDATE":
        error = mutations.update_plan(store, undo, tokens)
        print_error(error) if error else print("OK UPDATE " + tokens[1])
    elif command == "DEL":
        error = mutations.delete_plan(store, undo, tokens)
        print_error(error) if error else print("OK DEL " + tokens[1])
    elif command == "TRIP":
        error = mutations.add_trip(store, undo, tokens)
        print_error(error) if error else print("OK TRIP " + tokens[1])
    elif command == "COMPARE":
        handle_compare(store, tokens)
    elif command == "STATS":
        handle_stats(store, tokens)
    elif command == "UNDO":
        handle_undo(store, undo, tokens)
    else:
        print_error("UNKNOWN_CMD")


def run():
    store = store_module()
    undo = history.History()
    for raw_line in sys.stdin:
        tokens = parser.tokenize(raw_line)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        dispatch(store, undo, tokens)


def store_module():
    from store import Store
    return Store()


def main():
    run()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
