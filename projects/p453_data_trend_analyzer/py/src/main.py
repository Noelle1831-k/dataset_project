"""Command router and stdin/stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def emit(text):
    print(text)


def handle_create(tokens, data, undo):
    if len(tokens) != 4:
        return "ERR ARG_COUNT"
    ident = parser.parse_int(tokens[1], 1, 1000000)
    name = parser.parse_name(tokens[2])
    values = parser.parse_values(tokens[3])
    error = mutations.create_series(data, ident, name, values)
    if error is not None:
        return "ERR " + error
    undo.push_create(ident)
    return "OK CREATE %d %d" % (ident, len(values))


def handle_set(tokens, data, undo):
    if len(tokens) != 4:
        return "ERR ARG_COUNT"
    ident = parser.parse_int(tokens[1], 1, 1000000)
    pos = parser.parse_int(tokens[2], 0, store.MAX_POINTS)
    value = parser.parse_int(tokens[3], -1000000, 1000000)
    error, info = mutations.set_value(data, ident, pos, value)
    if error is not None:
        return "ERR " + error
    undo.push_set(ident, info)
    series = data.find(ident)
    return "OK SET %d %d" % (ident, series.length())


def handle_delete(tokens, data, undo):
    if len(tokens) != 2:
        return "ERR ARG_COUNT"
    ident = parser.parse_int(tokens[1], 1, 1000000)
    error, series = mutations.delete_series(data, ident)
    if error is not None:
        return "ERR " + error
    undo.push_delete(series)
    return "OK DELETE %d" % ident


def handle_trend(tokens, data):
    if len(tokens) != 2 and len(tokens) != 3:
        return "ERR ARG_COUNT"
    ident = parser.parse_int(tokens[1], 1, 1000000)
    series = data.find(ident)
    if series is None:
        return "ERR NOT_FOUND"
    window = series.length()
    if len(tokens) == 3:
        window = parser.parse_int(tokens[2], 2, store.MAX_POINTS)
    if window < 2 or window > series.length():
        return "ERR RANGE"
    metric = analytics.trend_metrics(series, window)
    return ("OK TREND %d %s window=%d first=%d last=%d delta=%d dir=%s score=%d vol=%d"
            % (ident, series.name, metric["window"], metric["first"],
               metric["last"], metric["delta"], metric["dir"],
               metric["score"], metric["vol"]))


def handle_rank(tokens, data):
    if len(tokens) != 3:
        return "ERR ARG_COUNT"
    limit = parser.parse_int(tokens[1], 1, 512)
    direction = tokens[2]
    if direction not in query.DIRECTIONS:
        return "ERR BAD_DIR"
    entries = ranking.rank(data, direction, limit)
    lines = ["OK RANK %s %d" % (direction, len(entries))]
    lines.extend(ranking.rows(entries))
    return "\n".join(lines)


def handle_stats(tokens, data):
    if len(tokens) != 1:
        return "ERR ARG_COUNT"
    stat = analytics.statistics(data)
    return ("OK STATS series=%d points=%d mean_len=%d median_last=%d up=%d "
            "down=%d flat=%d best=%d best_score=%d"
            % (stat["series"], stat["points"], stat["mean_len"], stat["median"],
               stat["up"], stat["down"], stat["flat"], stat["best"],
               stat["best_score"]))


def dispatch(tokens, data, undo):
    command = tokens[0]
    if command == "CREATE":
        return handle_create(tokens, data, undo)
    if command == "SET":
        return handle_set(tokens, data, undo)
    if command == "DELETE":
        return handle_delete(tokens, data, undo)
    if command == "UNDO":
        if len(tokens) != 1:
            return "ERR ARG_COUNT"
        error, count = undo.undo(data)
        return "OK UNDO %d" % count if error is None else "ERR " + error
    if command == "TREND":
        return handle_trend(tokens, data)
    if command == "RANK":
        return handle_rank(tokens, data)
    if command == "STATS":
        return handle_stats(tokens, data)
    return "ERR UNKNOWN_COMMAND"


def main():
    data = store.Store()
    undo = history.History()
    for line in sys.stdin:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        try:
            output = dispatch(tokens, data, undo)
        except parser.ParseError as exc:
            output = "ERR " + exc.code
        except Exception:
            output = "ERR INTERNAL"
        emit(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
