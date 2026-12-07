"""Command router and stdin-to-stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def emit_rows(rows):
    for row in rows:
        print(row)


def dispatch(state, tokens):
    head = tokens[0]
    if head == "ADD":
        error = mutations.command_add(state, tokens)
    elif head == "UPDATE":
        error = mutations.command_update(state, tokens)
    elif head == "DELETE":
        error = mutations.command_delete(state, tokens)
    elif head == "UNDO":
        if len(tokens) != 1:
            error = "ARG_COUNT"
        elif history.stack_depth(state) == 0:
            error = "NO_HISTORY"
        else:
            kind = history.undo(state)
            if kind is None:
                error = "NO_HISTORY"
            else:
                print("OK UNDO " + kind)
                error = None
    elif head == "LIST":
        error = None
        if len(tokens) not in (2, 3):
            error = "ARG_COUNT"
        else:
            body_type = tokens[1]
            if body_type != "ALL" and not parser.valid_type(body_type):
                error = "TYPE"
            else:
                max_dist = None
                if len(tokens) == 3:
                    max_dist = parser.parse_range(tokens[2], 0, 100000)
                    if max_dist is None:
                        error = "VALUE"
                if error is None:
                    emit_rows(query.list_rows(state, body_type, max_dist))
    elif head == "TOP":
        error = None
        if len(tokens) != 3:
            error = "ARG_COUNT"
        elif tokens[1] not in ranking.METRIC_FIELDS:
            error = "FIELD"
        else:
            limit = parser.parse_range(tokens[2], 1, 100)
            if limit is None:
                error = "VALUE"
            else:
                emit_rows(ranking.top_rows(state, tokens[1], limit))
    elif head == "ROUTE":
        error = None
        if len(tokens) != 3:
            error = "ARG_COUNT"
        elif not parser.valid_id(tokens[1]):
            error = "ID"
        elif state.find(tokens[1]) is None:
            error = "NOT_FOUND"
        else:
            budget = parser.parse_range(tokens[2], 0, 1000000)
            if budget is None:
                error = "VALUE"
            else:
                emit_rows(ranking.route_rows(state, tokens[1], budget))
    elif head == "STATS":
        error = None
        if len(tokens) != 1:
            error = "ARG_COUNT"
        else:
            emit_rows(analytics.stats_rows(state))
    else:
        error = "UNKNOWN_CMD"
    if error is not None:
        print("ERR " + error)


def run(lines):
    state = store.Store()
    for line in lines:
        tokens = parser.split_tokens(line)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        dispatch(state, tokens)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
