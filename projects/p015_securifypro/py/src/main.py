import sys

from analytics import build_stats, category_report, source_occurrences
from history import History
from mutations import add_record, delete_record, undo_last, update_record
from parser import (parse_capacity, parse_id, parse_limit, parse_list,
                    parse_record)
from query import filter_records
from ranking import plan_response, ranked_records, risk_score
from store import Store


def error_block(code):
    return ["ERR " + code]


def list_block(store, args):
    options, code = parse_list(args)
    if options is None:
        return error_block(code)
    category, low, high = options
    records = store.all_records()
    occurrences = source_occurrences(records)
    selected = filter_records(store, category, low, high)
    lines = ["COUNT " + str(len(selected))]
    for record in selected:
        score = risk_score(record, occurrences)
        line = "{} {} {} {} {}".format(record["id"], record["severity"],
                                       record["category"], record["source"], score)
        lines.append(line)
    return lines


def top_block(store, args):
    limit, code = parse_limit(args, 1000)
    if limit is None:
        return error_block(code)
    records = store.all_records()
    occurrences = source_occurrences(records)
    ranked = ranked_records(records, occurrences, limit)
    lines = ["COUNT " + str(len(ranked))]
    for record, score in ranked:
        lines.append("{} {} {}".format(record["id"], score, record["severity"]))
    return lines


def plan_block(store, args):
    capacity, code = parse_capacity(args)
    if capacity is None:
        return error_block(code)
    records = store.all_records()
    occurrences = source_occurrences(records)
    value, cost, chosen = plan_response(records, occurrences, capacity)
    lines = ["VALUE " + str(value), "COST " + str(cost),
             "COUNT " + str(len(chosen))]
    if chosen:
        lines.append("IDS " + " ".join(str(item) for item in chosen))
    else:
        lines.append("IDS")
    return lines


def stats_block(store, history):
    records = store.all_records()
    stats = build_stats(records, history.depth())
    lines = [
        "COUNT " + str(stats["count"]),
        "TOTAL " + str(stats["total"]),
        "MEAN " + str(stats["mean"]),
        "MEDIAN " + str(stats["median"]),
        "MAX " + str(stats["max"]),
        "MIN " + str(stats["min"]),
        "UNDO " + str(stats["undo"]),
    ]
    lines.extend(category_report(stats))
    return lines


def execute_line(line, store, history):
    parts = line.split()
    if not parts:
        return []
    command = parts[0].upper()
    args = parts[1:]
    if command == "QUIT":
        return None
    if command in ("ADD", "UPDATE"):
        record, code = parse_record(args)
        if record is None:
            return error_block(code)
        if command == "ADD":
            code = add_record(store, history, record)
        else:
            code = update_record(store, history, record)
        if code is not None:
            return error_block(code)
        return ["OK " + command + " " + str(record["id"])]
    if command == "DELETE":
        record_id, code = parse_id(args)
        if record_id is None:
            return error_block(code)
        code = delete_record(store, history, record_id)
        if code is not None:
            return error_block(code)
        return ["OK DELETE " + str(record_id)]
    if command == "UNDO":
        if args:
            return error_block("ARGS")
        kind = undo_last(store, history)
        if kind == "EMPTY":
            return error_block("EMPTY")
        return ["OK UNDO " + kind]
    if command == "LIST":
        return list_block(store, args)
    if command == "TOP":
        return top_block(store, args)
    if command == "PLAN":
        return plan_block(store, args)
    if command == "STATS":
        if args:
            return error_block("ARGS")
        return stats_block(store, history)
    return error_block("CMD")


def main():
    store = Store()
    history = History()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            block = execute_line(line, store, history)
        except Exception:
            block = error_block("INTERNAL")
        if block is None:
            break
        for output in block:
            print(output)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
