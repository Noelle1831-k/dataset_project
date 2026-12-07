"""Stdin-to-stdout command router for the symptom analyzer."""

import sys

from analytics import compute_stats
from history import History
from mutations import create_record, delete_record, update_record
from parser import is_sym, parse_int, tokenize
from query import filter_range
from ranking import rank_records
from store import Store


def format_rows(rows):
    lines = []
    for rec in rows:
        lines.append(
            "ROW %d %s %d %d %d"
            % (rec["id"], rec["sym"], rec["day"], rec["severity"], rec["duration"])
        )
    lines.append("COUNT %d" % len(rows))
    return lines


def handle(tokens, store, history):
    cmd = tokens[0]
    size = len(tokens)
    if cmd == "LOG":
        if size != 5:
            return ["ERR SYNTAX"]
        sym = tokens[1]
        day = parse_int(tokens[2])
        severity = parse_int(tokens[3])
        duration = parse_int(tokens[4])
        if day is None or severity is None or duration is None:
            return ["ERR SYNTAX"]
        action, err = create_record(store, sym, day, severity, duration)
        if err is not None:
            return ["ERR " + err]
        history.record(action)
        return ["OK LOG %d" % action["rec"]["id"]]
    if cmd == "UPDATE":
        if size != 4:
            return ["ERR SYNTAX"]
        record_id = parse_int(tokens[1])
        severity = parse_int(tokens[2])
        duration = parse_int(tokens[3])
        if record_id is None or severity is None or duration is None:
            return ["ERR SYNTAX"]
        action, err = update_record(store, record_id, severity, duration)
        if err is not None:
            return ["ERR " + err]
        history.record(action)
        return ["OK UPDATE %d" % record_id]
    if cmd == "DELETE":
        if size != 2:
            return ["ERR SYNTAX"]
        record_id = parse_int(tokens[1])
        if record_id is None:
            return ["ERR SYNTAX"]
        action, err = delete_record(store, record_id)
        if err is not None:
            return ["ERR " + err]
        history.record(action)
        return ["OK DELETE %d" % record_id]
    if cmd == "UNDO":
        if size != 1:
            return ["ERR SYNTAX"]
        result, err = history.undo(store)
        if err is not None:
            return ["ERR " + err]
        return ["OK UNDO %s %d" % (result[0], result[1])]
    if cmd == "LIST":
        if size != 4:
            return ["ERR SYNTAX"]
        sym = tokens[1]
        start = parse_int(tokens[2])
        end = parse_int(tokens[3])
        if start is None or end is None:
            return ["ERR SYNTAX"]
        if sym != "*" and not is_sym(sym):
            return ["ERR SYM"]
        if start < 1 or end > 10000 or start > end:
            return ["ERR RANGE"]
        return format_rows(filter_range(store, sym, start, end))
    if cmd == "RANK":
        if size != 2 and size != 3:
            return ["ERR SYNTAX"]
        limit = parse_int(tokens[1])
        if limit is None:
            return ["ERR SYNTAX"]
        if limit < 1 or limit > 1000:
            return ["ERR ARG"]
        sym = tokens[2] if size == 3 else "*"
        if sym != "*" and not is_sym(sym):
            return ["ERR SYM"]
        rows = rank_records(store, limit, sym)
        lines = []
        pos = 1
        for rec in rows:
            lines.append(
                "RANK %d %d %s %d %d %d"
                % (pos, rec["id"], rec["sym"], rec["day"], rec["severity"], rec["duration"])
            )
            pos += 1
        lines.append("COUNT %d" % len(rows))
        return lines
    if cmd == "STATS":
        if size != 2:
            return ["ERR SYNTAX"]
        sym = tokens[1]
        if sym != "*" and not is_sym(sym):
            return ["ERR SYM"]
        return [compute_stats(store, sym)]
    return ["ERR SYNTAX"]


def main():
    store = Store()
    history = History()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT" or tokens[0] == "EOF":
            if len(tokens) == 1:
                break
            print("ERR SYNTAX")
            continue
        for line in handle(tokens, store, history):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
