import sys
from parser import split_line, parse_day, parse_amount, parse_kind, parse_uint, valid_id, valid_category
from store import make_store
from mutations import add_entry, update_entry, delete_entry
from history import history_depth, push_record, undo_last
from query import list_schedule
from ranking import rank_schedule
from analytics import summary_line


def fail(code):
    print(f"ERR {code}")


def handle_add(store, stack, args):
    if len(args) != 5:
        fail("ARGS")
        return
    ident, kind_text, amount_text, day_text, category = args
    kind = parse_kind(kind_text)
    amount = parse_amount(amount_text)
    day = parse_day(day_text)
    if not valid_id(ident) or kind is None or amount is None or day is None or not valid_category(category):
        fail("TYPE")
        return
    code, record = add_entry(store, ident, kind, amount, day, category)
    if code != "OK":
        fail(code)
        return
    push_record(stack, record)
    print(f"OK ADD {ident}")


def handle_update(store, stack, args):
    if len(args) != 4:
        fail("ARGS")
        return
    ident, amount_text, day_text, category = args
    amount = parse_amount(amount_text)
    day = parse_day(day_text)
    if not valid_id(ident) or amount is None or day is None or not valid_category(category):
        fail("TYPE")
        return
    code, record = update_entry(store, ident, amount, day, category)
    if code != "OK":
        fail(code)
        return
    push_record(stack, record)
    print(f"OK UPDATE {ident}")


def handle_delete(store, stack, args):
    if len(args) != 1:
        fail("ARGS")
        return
    ident = args[0]
    if not valid_id(ident):
        fail("TYPE")
        return
    code, record = delete_entry(store, ident)
    if code != "OK":
        fail(code)
        return
    push_record(stack, record)
    print(f"OK DELETE {ident}")


def handle_list(store, args):
    if len(args) != 2 and len(args) != 3:
        fail("ARGS")
        return
    low = parse_day(args[0])
    high = parse_day(args[1])
    kind = None
    if len(args) == 3:
        kind = parse_kind(args[2])
    if low is None or high is None or (len(args) == 3 and kind is None):
        fail("TYPE")
        return
    if low > high:
        fail("RANGE")
        return
    found = list_schedule(store, low, high, kind)
    for entry in found:
        print(f"ITEM {entry.line()}")
    print(f"LISTEND {len(found)}")


def handle_rank(store, args):
    if len(args) != 3 and len(args) != 4:
        fail("ARGS")
        return
    low = parse_day(args[0])
    high = parse_day(args[1])
    limit = parse_uint(args[2], 1, 2000)
    kind = None
    if len(args) == 4:
        kind = parse_kind(args[3])
    if low is None or high is None or limit is None or (len(args) == 4 and kind is None):
        fail("TYPE")
        return
    if low > high:
        fail("RANGE")
        return
    shown, total = rank_schedule(store, low, high, limit, kind)
    for index, entry in enumerate(shown, 1):
        print(f"RANK {index} {entry.line()}")
    print(f"RANKEND {len(shown)} {total}")


def handle_summary(store, args):
    if len(args) != 2:
        fail("ARGS")
        return
    low = parse_day(args[0])
    high = parse_day(args[1])
    if low is None or high is None:
        fail("TYPE")
        return
    if low > high:
        fail("RANGE")
        return
    print(summary_line(store, low, high))


def run(stream):
    store = make_store()
    stack = []
    for raw in stream:
        command, args = split_line(raw)
        if command is None:
            continue
        if command == "QUIT":
            break
        if command == "ADD":
            handle_add(store, stack, args)
        elif command == "UPDATE":
            handle_update(store, stack, args)
        elif command == "DELETE":
            handle_delete(store, stack, args)
        elif command == "LIST":
            handle_list(store, args)
        elif command == "RANK":
            handle_rank(store, args)
        elif command == "SUMMARY":
            handle_summary(store, args)
        elif command == "UNDO":
            if len(args) != 0:
                fail("ARGS")
            elif history_depth(stack) == 0:
                print("UNDO EMPTY")
            else:
                record = undo_last(store, stack)
                print(f"UNDO OK {record['op']} {record['id']}")
        else:
            fail("UNKNOWN")
    return 0


def main():
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
