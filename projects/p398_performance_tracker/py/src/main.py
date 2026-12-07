"""Command router and deterministic stdin-to-stdout execution loop."""

import sys

from analytics import format_stats, summarize
from history import History
from mutations import add_athlete, delete_athlete, set_metric, undo_last
from parser import (
    TOTAL,
    metric_limit,
    metric_name,
    parse_int,
    parse_metric,
    split_line,
    valid_name,
)
from query import filter_records
from ranking import top_records
from store import Athlete, Store, metric_value


def execute(tokens, store, history):
    """Interpret one tokenized command and return output lines plus stop flag."""
    command = tokens[0]
    if command == "ADD":
        if len(tokens) != 6:
            return ["ERR ARG"], False
        athlete_id = parse_int(tokens[1])
        if athlete_id is None:
            return ["ERR ARG"], False
        if athlete_id < 1 or athlete_id > 1000000:
            return ["ERR RANGE"], False
        if not valid_name(tokens[2]):
            return ["ERR ARG"], False
        values = []
        for token in tokens[3:]:
            value = parse_int(token)
            if value is None:
                return ["ERR ARG"], False
            if value < 0 or value > 100:
                return ["ERR RANGE"], False
            values.append(value)
        code = add_athlete(store, history, athlete_id, tokens[2], values[0], values[1], values[2])
        if code is not None:
            return [f"ERR {code}"], False
        return [f"OK ADD {athlete_id}"], False

    if command == "SET":
        if len(tokens) != 4:
            return ["ERR ARG"], False
        athlete_id = parse_int(tokens[1])
        if athlete_id is None:
            return ["ERR ARG"], False
        if athlete_id < 1 or athlete_id > 1000000:
            return ["ERR RANGE"], False
        metric = parse_metric(tokens[2], False)
        if metric is None:
            return ["ERR METRIC"], False
        value = parse_int(tokens[3])
        if value is None:
            return ["ERR ARG"], False
        if value < 0 or value > metric_limit(metric):
            return ["ERR RANGE"], False
        code = set_metric(store, history, athlete_id, metric, value)
        if code is not None:
            return [f"ERR {code}"], False
        return [f"OK SET {athlete_id} {metric_name(metric)} {value}"], False

    if command == "DEL":
        if len(tokens) != 2:
            return ["ERR ARG"], False
        athlete_id = parse_int(tokens[1])
        if athlete_id is None:
            return ["ERR ARG"], False
        if athlete_id < 1 or athlete_id > 1000000:
            return ["ERR RANGE"], False
        code = delete_athlete(store, history, athlete_id)
        if code is not None:
            return [f"ERR {code}"], False
        return [f"OK DEL {athlete_id}"], False

    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARG"], False
        replay = undo_last(store, history)
        if replay is None:
            return ["ERR EMPTY"], False
        kind, athlete_id = replay
        return [f"OK UNDO {kind} {athlete_id}"], False

    if command == "LIST":
        if len(tokens) not in (1, 3):
            return ["ERR ARG"], False
        metric = TOTAL
        minimum = None
        if len(tokens) == 3:
            metric = parse_metric(tokens[1], True)
            if metric is None:
                return ["ERR METRIC"], False
            minimum = parse_int(tokens[2])
            if minimum is None:
                return ["ERR ARG"], False
            if minimum < 0 or minimum > metric_limit(metric):
                return ["ERR RANGE"], False
        rows = filter_records(store, metric, minimum)
        if not rows:
            return ["NONE"], False
        lines = []
        for athlete in rows:
            lines.append(
                f"ATH {athlete.id} {athlete.name} {athlete.speed} "
                f"{athlete.agility} {athlete.accuracy} {athlete.total()}"
            )
        return lines, False

    if command == "TOP":
        if len(tokens) not in (2, 3):
            return ["ERR ARG"], False
        limit = parse_int(tokens[1])
        if limit is None:
            return ["ERR ARG"], False
        if limit < 1 or limit > 500:
            return ["ERR RANGE"], False
        metric = TOTAL
        if len(tokens) == 3:
            metric = parse_metric(tokens[2], True)
            if metric is None:
                return ["ERR METRIC"], False
        ranked = top_records(store, limit, metric)
        if not ranked:
            return ["NONE"], False
        lines = []
        position = 0
        for value, athlete in ranked:
            position += 1
            lines.append(f"RANK {position} {athlete.id} {athlete.name} {value}")
        return lines, False

    if command == "STATS":
        if len(tokens) not in (1, 2):
            return ["ERR ARG"], False
        metric = TOTAL
        if len(tokens) == 2:
            metric = parse_metric(tokens[1], True)
            if metric is None:
                return ["ERR METRIC"], False
        return [format_stats(summarize(store, metric))], False

    if command == "QUIT":
        if len(tokens) != 1:
            return ["ERR ARG"], False
        return [], True
    return ["ERR SYNTAX"], False


def main():
    store = Store()
    history = History()
    for line in sys.stdin:
        tokens = split_line(line)
        if not tokens:
            continue
        lines, stop = execute(tokens, store, history)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
