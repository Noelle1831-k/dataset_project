"""CLI router and stdin-to-stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def emit_error(code):
    print("ERR " + code)


def require_args(args, count):
    return len(args) == count


def discard(hist, catalog):
    restored = hist.undo()
    if restored is not None:
        catalog.clear()
        catalog.update(restored)


def run_text(text):
    catalog = store.new_catalog()
    hist = history.History()
    for raw_line in text.splitlines():
        tokens = parser.tokenize(raw_line)
        if not tokens:
            continue
        command = tokens[0]
        args = tokens[1:]
        if command == "QUIT":
            if args:
                emit_error("ARGS")
                continue
            break
        if command == "SET":
            if not require_args(args, 3):
                emit_error("ARGS")
                continue
            if not parser.valid_id(args[0]):
                emit_error("ID")
                continue
            date = parser.parse_int(args[1])
            range_error = parser.check_range(date, 1, 99999999)
            if range_error:
                emit_error(range_error)
                continue
            if not parser.valid_title(args[2]):
                emit_error("WORD")
                continue
            hist.record(catalog)
            result = mutations.set_meeting(catalog, args[0], date, args[2])
            if result["err"]:
                discard(hist, catalog)
                emit_error(result["err"])
            elif result["created"]:
                print("OK SET " + args[0] + " CREATE")
            else:
                print("OK SET " + args[0] + " UPDATE")
        elif command == "JOIN":
            if not require_args(args, 4):
                emit_error("ARGS")
                continue
            if not parser.valid_id(args[0]):
                emit_error("ID")
                continue
            if not parser.valid_word(args[1]) or not parser.valid_word(args[2]):
                emit_error("WORD")
                continue
            weight = parser.parse_int(args[3])
            range_error = parser.check_range(weight, 1, 9)
            if range_error:
                emit_error(range_error)
                continue
            hist.record(catalog)
            result = mutations.join_meeting(catalog, args[0], args[1], args[2], weight)
            if result["err"]:
                discard(hist, catalog)
                emit_error(result["err"])
            else:
                print("OK JOIN " + args[0] + " " + args[1] + " " + str(result["count"]))
        elif command == "NOTE":
            if not require_args(args, 4):
                emit_error("ARGS")
                continue
            if not parser.valid_id(args[0]):
                emit_error("ID")
                continue
            if not parser.valid_word(args[1]):
                emit_error("WORD")
                continue
            minutes = parser.parse_int(args[2])
            duration = parser.parse_int(args[3])
            first_error = parser.check_range(minutes, 1, 600)
            second_error = parser.check_range(duration, 1, 600)
            range_error = first_error or second_error
            if range_error:
                emit_error(range_error)
                continue
            hist.record(catalog)
            result = mutations.add_note(catalog, args[0], args[1], minutes, duration)
            if result["err"]:
                discard(hist, catalog)
                emit_error(result["err"])
            else:
                print("OK NOTE " + args[0] + " " + args[1] + " " + str(result["count"]))
        elif command == "CLOSE":
            if not require_args(args, 1):
                emit_error("ARGS")
                continue
            if not parser.valid_id(args[0]):
                emit_error("ID")
                continue
            hist.record(catalog)
            result = mutations.close_meeting(catalog, args[0], ranking.meeting_score)
            if result["err"]:
                discard(hist, catalog)
                emit_error(result["err"])
            else:
                print("OK CLOSE " + args[0] + " " + str(result["score"]))
        elif command == "LIST":
            if not require_args(args, 1):
                emit_error("ARGS")
                continue
            scope = parser.parse_scope(args[0])
            if scope is None:
                emit_error("SCOPE")
                continue
            rows = query.list_meetings(catalog, scope, ranking.meeting_score)
            if not rows:
                print("EMPTY")
            for row in rows:
                print("MEETING " + row["id"] + " " + str(row["date"]) + " " + row["status"] + " " + str(row["attendees"]) + " " + str(row["notes"]) + " " + str(row["score"]))
        elif command == "TOP":
            if not require_args(args, 1):
                emit_error("ARGS")
                continue
            limit = parser.parse_int(args[0])
            range_error = parser.check_range(limit, 1, 64)
            if range_error:
                emit_error(range_error)
                continue
            rows = ranking.top_meetings(catalog, limit)
            if not rows:
                print("EMPTY")
            position = 1
            for row in rows:
                print("RANK " + str(position) + " " + row["id"] + " " + str(row["score"]))
                position += 1
        elif command == "STATS":
            if not require_args(args, 2):
                emit_error("ARGS")
                continue
            date_from = parser.parse_int(args[0])
            date_to = parser.parse_int(args[1])
            first_error = parser.check_range(date_from, 1, 99999999)
            second_error = parser.check_range(date_to, 1, 99999999)
            range_error = first_error or second_error
            if range_error:
                emit_error(range_error)
                continue
            if date_from > date_to:
                emit_error("RANGE")
                continue
            result = analytics.compute_stats(catalog, date_from, date_to, ranking.meeting_score)
            print("STATS " + str(result["count"]) + " " + str(result["closed"]) + " " + str(result["attendees"]) + " " + str(result["notes"]) + " " + str(result["minutes"]) + " " + str(result["mean_score"]))
        elif command == "UNDO":
            if args:
                emit_error("ARGS")
                continue
            restored = hist.undo()
            if restored is None:
                emit_error("EMPTY_HISTORY")
                continue
            catalog.clear()
            catalog.update(restored)
            print("OK UNDO")
        else:
            emit_error("UNKNOWN")


if __name__ == "__main__":
    run_text(sys.stdin.read())
