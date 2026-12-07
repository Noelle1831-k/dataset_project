import sys
import parser
import store
import mutations
import history
import query
import ranking
import analytics


def err(code):
    print("ERR " + code)


def cmd_new(app, args):
    if len(args) != 2:
        err("SYNTAX")
        return
    name = args[0]
    cap = parser.parse_cap(args[1])
    if not parser.valid_name(name) or cap is None:
        err("ARG")
        return
    mutations.do_new(app, name, cap)


def cmd_add(app, args):
    if len(args) != 2:
        err("SYNTAX")
        return
    value = parser.parse_value(args[1])
    if value is None:
        err("ARG")
        return
    mutations.do_add(app, args[0], value)


def cmd_del(app, args):
    if len(args) != 2:
        err("SYNTAX")
        return
    value = parser.parse_value(args[1])
    if value is None:
        err("ARG")
        return
    mutations.do_del(app, args[0], value)


def cmd_set(app, args):
    if len(args) != 3:
        err("SYNTAX")
        return
    slot = parser.parse_int(args[1])
    value = parser.parse_value(args[2])
    if slot is None or value is None:
        err("ARG")
        return
    mutations.do_set(app, args[0], slot, value)


def cmd_freq(app, args):
    if len(args) != 1 and len(args) != 3:
        err("SYNTAX")
        return
    index = store.find_ds(app, args[0])
    if index < 0:
        err("NOENT")
        return
    low = None
    high = None
    if len(args) == 3:
        low = parser.parse_int(args[1])
        high = parser.parse_int(args[2])
        if low is None or high is None:
            err("ARG")
            return
        if low > high:
            err("RANGE")
            return
    table, matched = query.freq_table(app.sets[index], low, high)
    print(f"FREQ {args[0]} {len(table)} {matched}")
    for value, count in table:
        print(f"v {value} c {count}")


def cmd_top(app, args):
    if len(args) != 2:
        err("SYNTAX")
        return
    count = parser.parse_positive(args[1])
    if count is None:
        err("ARG")
        return
    index = store.find_ds(app, args[0])
    if index < 0:
        err("NOENT")
        return
    ranking.print_top(app.sets[index], args[0], count)


def cmd_stats(app, args):
    if len(args) != 1:
        err("SYNTAX")
        return
    index = store.find_ds(app, args[0])
    if index < 0:
        err("NOENT")
        return
    ds = app.sets[index]
    if len(ds.values) == 0:
        err("EMPTY")
        return
    analytics.print_stats(ds, args[0])


def cmd_undo(app, args):
    if len(args) > 1:
        err("SYNTAX")
        return
    count = 1
    if len(args) == 1:
        count = parser.parse_positive(args[0])
        if count is None:
            err("ARG")
            return
    applied = history.undo_many(app, count)
    if applied < 0:
        err("UNDO")
        return
    print(f"OK UNDO {applied} {len(app.hist)}")


def run_line(app, line):
    tokens = parser.split_ws(line)
    if len(tokens) == 0:
        return True
    cmd = tokens[0]
    args = tokens[1:]
    if cmd == "QUIT":
        if len(args) != 0:
            err("SYNTAX")
            return True
        return False
    if cmd == "NEW":
        cmd_new(app, args)
    elif cmd == "ADD":
        cmd_add(app, args)
    elif cmd == "DEL":
        cmd_del(app, args)
    elif cmd == "SET":
        cmd_set(app, args)
    elif cmd == "FREQ":
        cmd_freq(app, args)
    elif cmd == "TOP":
        cmd_top(app, args)
    elif cmd == "STATS":
        cmd_stats(app, args)
    elif cmd == "UNDO":
        cmd_undo(app, args)
    else:
        err("CMD")
    return True


def main():
    app = store.App()
    for raw in sys.stdin:
        line = raw.strip()
        if line == "":
            continue
        try:
            keep = run_line(app, line)
        except Exception:
            err("SYNTAX")
            keep = True
        if not keep:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
