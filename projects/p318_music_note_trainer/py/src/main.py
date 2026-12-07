"""stdin/stdout command loop for the Music Note Trainer."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import mutations
from parser import in_range, parse_ints, split_command
import ranking
from store import Store


def validated(args, count):
    if len(args) != count:
        return None, "ERR SYNTAX"
    values = parse_ints(args)
    if values is None:
        return None, "ERR TYPE"
    return values, None


def handle_add(store, undo_log, args):
    values, error = validated(args, 4)
    if error is not None:
        return error
    exercise_id, note, interval, difficulty = values
    if not in_range(exercise_id, 1, 999999) or not in_range(note, 0, 11):
        return "ERR RANGE"
    if not in_range(interval, 1, 12) or not in_range(difficulty, 1, 5):
        return "ERR RANGE"
    return mutations.add_exercise(store, undo_log, exercise_id, note, interval, difficulty)


def handle_answer(store, undo_log, args):
    values, error = validated(args, 2)
    if error is not None:
        return error
    exercise_id, pitch = values
    if not in_range(exercise_id, 1, 999999) or not in_range(pitch, 0, 11):
        return "ERR RANGE"
    return mutations.answer_exercise(store, undo_log, exercise_id, pitch)


def handle_update(store, undo_log, args):
    values, error = validated(args, 4)
    if error is not None:
        return error
    exercise_id, note, interval, difficulty = values
    if not in_range(exercise_id, 1, 999999) or not in_range(note, 0, 11):
        return "ERR RANGE"
    if not in_range(interval, 1, 12) or not in_range(difficulty, 1, 5):
        return "ERR RANGE"
    return mutations.update_exercise(store, undo_log, exercise_id, note, interval, difficulty)


def handle_delete(store, undo_log, args):
    values, error = validated(args, 1)
    if error is not None:
        return error
    if not in_range(values[0], 1, 999999):
        return "ERR RANGE"
    return mutations.delete_exercise(store, undo_log, values[0])


def run():
    store = Store()
    undo_log = []
    for line in sys.stdin:
        command, args = split_command(line)
        if command is None:
            continue
        if command == "QUIT":
            break
        if command == "ADD":
            output = handle_add(store, undo_log, args)
        elif command == "ANSWER":
            output = handle_answer(store, undo_log, args)
        elif command == "UPDATE":
            output = handle_update(store, undo_log, args)
        elif command == "DELETE":
            output = handle_delete(store, undo_log, args)
        elif command == "UNDO":
            if args:
                output = "ERR SYNTAX"
            elif not undo_log:
                output = "ERR EMPTY_HISTORY"
            else:
                mutations.history.undo(store, undo_log)
                output = "OK UNDO"
        elif command == "RANK":
            values, error = validated(args, 3)
            if error is not None:
                output = error
            else:
                low, high, limit = values
                valid = in_range(low, 1, 5) and in_range(high, 1, 5)
                valid = valid and in_range(limit, 0, 100000) and low <= high
                if not valid:
                    output = "ERR RANGE"
                else:
                    rows = ranking.ranked(store, low, high, limit)
                    output = "RANK %d" % len(rows)
                    print(output)
                    for item in rows:
                        print(analytics.format_rank_row(item))
                    continue
        elif command == "STATS":
            output = "ERR SYNTAX" if args else analytics.stats_line(store)
        else:
            output = "ERR SYNTAX"
        print(output)


if __name__ == "__main__":
    run()
