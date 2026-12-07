"""stdin/stdout command dispatcher for the duplication finder."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def parse_or_error(text, low, high, code):
    ok, value = parser.parse_int_range(text, low, high)
    return (ok, value, None if ok else code)


def handle(fields, state):
    command = fields[0].upper()
    if command == "ADD":
        if len(fields) != 5:
            return "ERR ARGS"
        ok, block_id, err = parse_or_error(fields[1], 1, 999999, "ERR ID")
        if not ok:
            return err
        ok, line_no, err = parse_or_error(fields[3], 1, 1000000000, "ERR LINE")
        if not ok:
            return err
        if not parser.valid_name(fields[2], parser.FILE_LEN):
            return "ERR FILE"
        tokens = parser.parse_tokens(fields[4])
        if tokens is None:
            return "ERR TOKENS"
        err = mutations.add_block(state, block_id, fields[2], line_no, tokens)
        return err if err else "OK ADD {}".format(block_id)
    if command == "UPDATE":
        if len(fields) != 5:
            return "ERR ARGS"
        ok, block_id, err = parse_or_error(fields[1], 1, 999999, "ERR ID")
        if not ok:
            return err
        ok, line_no, err = parse_or_error(fields[3], 1, 1000000000, "ERR LINE")
        if not ok:
            return err
        if not parser.valid_name(fields[2], parser.FILE_LEN):
            return "ERR FILE"
        tokens = parser.parse_tokens(fields[4])
        if tokens is None:
            return "ERR TOKENS"
        err = mutations.update_block(state, block_id, fields[2], line_no, tokens)
        return err if err else "OK UPDATE {}".format(block_id)
    if command == "DELETE":
        if len(fields) != 2:
            return "ERR ARGS"
        ok, block_id, err = parse_or_error(fields[1], 1, 999999, "ERR ID")
        if not ok:
            return err
        err = mutations.delete_block(state, block_id)
        return err if err else "OK DELETE {}".format(block_id)
    if command == "UNDO":
        if len(fields) != 1:
            return "ERR ARGS"
        err, message = history.undo(state)
        return err if err else message
    if command == "DUP":
        if len(fields) not in (2, 3):
            return "ERR ARGS"
        ok, threshold, err = parse_or_error(fields[1], 0, 10000, "ERR NUM")
        if not ok:
            return err
        limit = 20
        if len(fields) == 3:
            ok, limit, err = parse_or_error(fields[2], 1, 100, "ERR LIMIT")
            if not ok:
                return err
        ranking.find_pairs(state, threshold, limit)
        return None
    if command == "LIST":
        if len(fields) != 4:
            return "ERR ARGS"
        if not parser.valid_prefix(fields[1]):
            return "ERR PREFIX"
        ok, min_line, err = parse_or_error(fields[2], 1, 1000000000, "ERR LINE")
        if not ok:
            return err
        ok, max_line, err = parse_or_error(fields[3], 1, 1000000000, "ERR LINE")
        if not ok:
            return err
        if min_line > max_line:
            return "ERR RANGE"
        for line in query.list_blocks(state, fields[1], min_line, max_line):
            print(line)
        return None
    if command == "STATS":
        if len(fields) != 1:
            return "ERR ARGS"
        analytics.stats_lines(state)
        return None
    return "ERR UNKNOWN"


def main():
    state = store.new_store()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        fields = parser.split_fields(line)
        if not fields:
            continue
        if fields[0].upper() == "QUIT":
            if len(fields) == 1:
                return
            print("ERR ARGS")
            continue
        message = handle(fields, state)
        if message is not None:
            print(message)


if __name__ == "__main__":
    main()
