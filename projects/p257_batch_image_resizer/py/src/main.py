import sys

import analytics
import history
import mutations
import query
import ranking
import store
from parser import (
    CliError, parse_algo, parse_command, parse_dimension,
    parse_format, parse_id, parse_integer, parse_mode,
)


def parse_arguments(command, raw):
    if command == "ADD":
        return [
            parse_id(raw[0]), parse_format(raw[1]),
            parse_dimension(raw[2]), parse_dimension(raw[3]),
            parse_dimension(raw[4]), parse_dimension(raw[5]),
        ]
    if command == "SET":
        return [parse_id(raw[0]), parse_mode(raw[1]), parse_algo(raw[2])]
    if command == "RESIZE" or command == "DEL":
        return [parse_id(raw[0])]
    if command == "RANK":
        return [parse_integer(raw[0])]
    if command == "LIST":
        return [raw[0] if raw else None]
    return []


def emit_mutation(state, command, args):
    saved = history.snapshot(state)
    result = mutations.apply_mutation(state, command, args)
    history.record(state, command, saved)
    if command == "ADD":
        print("OK ADD {} {} {}".format(result[1], result[2], result[3]))
    elif command == "SET":
        print("OK SET {} {} {} {} {}".format(
            result[1], result[2], result[3], result[4], result[5]
        ))
    elif command == "RESIZE":
        print("OK RESIZE {} {} {} {} {}".format(
            result[1], result[2], result[3], result[4], result[5]
        ))
    else:
        print("OK DEL {}".format(result[1]))


def execute(state, command, raw):
    if command in ("ADD", "SET", "RESIZE", "DEL"):
        emit_mutation(state, command, parse_arguments(command, raw))
        return True
    if command == "UNDO":
        label = history.undo(state)
        print("OK UNDO {}".format(label))
        return True
    if command == "LIST":
        args = parse_arguments(command, raw)
        for line in query.list_lines(state, args[0]):
            print(line)
        return True
    if command == "RANK":
        args = parse_arguments(command, raw)
        for line in ranking.rank_images(state, args[0]):
            print(line)
        return True
    if command == "STATS":
        print(analytics.stats_line(state))
        return True
    return False


def main():
    state = store.new_state()
    for line in sys.stdin:
        try:
            parsed = parse_command(line)
            if parsed is None:
                continue
            command, raw = parsed
            if command == "QUIT":
                break
            execute(state, command, raw)
        except CliError as error:
            print("ERR {}".format(error.code))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
