import sys

import analytics
import history as history_module
import mutations
import parser
import query
import ranking
from history import History
from store import Store


def emit_error(code):
    print("ERR {}".format(code))


def handle_add(store, record, tokens):
    if len(tokens) != 6 or not parser.parse_shot_args(tokens[1:]):
        emit_error("BAD_ARG")
        return
    values = parser.parse_shot_args(tokens[1:])
    error = mutations.add_shot(store, record, values)
    if error is not None:
        emit_error(error)
        return
    print("OK ADD {}".format(values["id"]))


def handle_update(store, record, tokens):
    if len(tokens) != 6 or not parser.parse_shot_args(tokens[1:]):
        emit_error("BAD_ARG")
        return
    values = parser.parse_shot_args(tokens[1:])
    error = mutations.update_shot(store, record, values)
    if error is not None:
        emit_error(error)
        return
    print("OK UPDATE {}".format(values["id"]))


def handle_delete(store, record, tokens):
    if len(tokens) != 2 or not parser.valid_name(tokens[1]):
        emit_error("BAD_ARG")
        return
    error = mutations.delete_shot(store, record, tokens[1])
    if error is not None:
        emit_error(error)
        return
    print("OK DEL {}".format(tokens[1]))


def handle_undo(store, record, tokens):
    if len(tokens) != 1:
        emit_error("BAD_ARG")
        return
    entry = history_module.undo(store, record)
    if entry is None:
        emit_error("NO_HISTORY")
        return
    print("UNDO {} {}".format(entry["kind"], entry["id"]))


def handle_list(store, tokens):
    if len(tokens) != 3:
        emit_error("BAD_ARG")
        return
    player = tokens[1]
    status = parser.parse_status(tokens[2])
    if (player != "*" and not parser.valid_name(player)) or status is None:
        emit_error("BAD_ARG")
        return
    query.list_shots(store, player, status)


def handle_rank(store, tokens):
    if len(tokens) != 3:
        emit_error("BAD_ARG")
        return
    metric = parser.parse_metric(tokens[1])
    top_n = parser.parse_uint(tokens[2], 1, 50)
    if metric is None or top_n is None:
        emit_error("BAD_ARG")
        return
    ranking.rank_players(store, metric, top_n)


def handle_stats(store, tokens):
    if len(tokens) > 2:
        emit_error("BAD_ARG")
        return
    scope = "*" if len(tokens) == 1 else tokens[1]
    if scope != "*" and not parser.valid_name(scope):
        emit_error("BAD_ARG")
        return
    stats = analytics.stats_for_scope(store, scope)
    if stats is None:
        emit_error("NOT_FOUND")
        return
    analytics.print_stats(scope, stats)


def dispatch(store, record, tokens):
    command = tokens[0]
    if command == "ADD":
        handle_add(store, record, tokens)
    elif command == "UPDATE":
        handle_update(store, record, tokens)
    elif command == "DEL":
        handle_delete(store, record, tokens)
    elif command == "UNDO":
        handle_undo(store, record, tokens)
    elif command == "LIST":
        handle_list(store, tokens)
    elif command == "RANK":
        handle_rank(store, tokens)
    elif command == "STATS":
        handle_stats(store, tokens)
    else:
        emit_error("BAD_CMD")


def main():
    store = Store()
    record = History()
    for line in sys.stdin:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                return 0
            emit_error("BAD_ARG")
            continue
        dispatch(store, record, tokens)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
