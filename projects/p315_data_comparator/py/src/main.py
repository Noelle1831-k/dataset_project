"""Command router and stdin -> stdout execution loop."""

import sys
from parser import tokenize
from store import new_store
from history import History
from mutations import cmd_create, cmd_add, cmd_set, cmd_del, cmd_undo
from query import cmd_compare, cmd_diffs, cmd_dump
from ranking import cmd_rank
from analytics import cmd_stats


def render_compare(a, b, info):
    lines = ["CMP %s %s common=%d miss_a=%d miss_b=%d cols=%d diffs=%d delta=%d"
             % (a, b, info["common"], info["miss_a"], info["miss_b"],
                info["cols"], info["diffs"], info["delta"])]
    for item in info["detail"]:
        lines.append("COL %d diffs=%d delta=%d max=%d"
                     % (item["col"], item["diffs"], item["delta"], item["max"]))
    lines.append("END")
    return lines


def handle(word, args, store, hist):
    if word == "CREATE":
        err, info = cmd_create(store, hist, args)
        if err is not None:
            return ["ERR " + err]
        return ["OK CREATE %s cols=%d" % (info["name"], info["cols"])]
    if word == "ADD":
        err, info = cmd_add(store, hist, args)
        if err is not None:
            return ["ERR " + err]
        return ["OK ADD %s row=%d" % (info["name"], info["row"])]
    if word == "SET":
        err, info = cmd_set(store, hist, args)
        if err is not None:
            return ["ERR " + err]
        return ["OK SET %s row=%d col=%d val=%d"
                % (info["name"], info["row"], info["col"], info["val"])]
    if word == "DEL":
        err, info = cmd_del(store, hist, args)
        if err is not None:
            return ["ERR " + err]
        return ["OK DEL %s row=%d" % (info["name"], info["row"])]
    if word == "UNDO":
        err, info = cmd_undo(store, hist, args)
        if err is not None:
            return ["ERR " + err]
        return ["OK UNDO n=%d depth=%d" % (info["n"], info["depth"])]
    if word == "COMPARE":
        err, info = cmd_compare(store, args)
        if err is not None:
            return ["ERR " + err]
        return render_compare(args[0], args[1], info)
    if word == "DIFFS":
        err, info = cmd_diffs(store, args)
        if err is not None:
            return ["ERR " + err]
        lines = ["DIFFS %s %s col=%d n=%d delta=%d"
                 % (args[0], args[1], info["col"], len(info["rows"]),
                    info["delta"])]
        for item in info["rows"]:
            lines.append("D row=%d d=%d a=%d b=%d"
                         % (item["row"], item["d"], item["a"], item["b"]))
        lines.append("END")
        return lines
    if word == "RANK":
        err, info = cmd_rank(store, args)
        if err is not None:
            return ["ERR " + err]
        lines = ["RANK col=%d k=%d n=%d" % (info["col"], info["k"], info["n"])]
        for item in info["rows"]:
            lines.append("R row=%d d=%d a=%d b=%d"
                         % (item["row"], item["d"], item["a"], item["b"]))
        lines.append("END")
        return lines
    if word == "STATS":
        err, info = cmd_stats(store, args)
        if err is not None:
            return ["ERR " + err]
        return ["STATS %s rows=%d cols=%d cells=%d sum=%d mean=%d min=%d max=%d distinct=%d"
                % (args[0], info["rows"], info["cols"], info["cells"],
                   info["sum"], info["mean"], info["min"], info["max"],
                   info["distinct"])]
    if word == "DUMP":
        err, info = cmd_dump(store, args)
        if err is not None:
            return ["ERR " + err]
        lines = ["DUMP %s rows=%d" % (info["name"], len(info["rows"]))]
        for item in info["rows"]:
            lines.append("ROW %d %s" % (item["row"], " ".join(str(v) for v in item["v"])))
        lines.append("END")
        return lines
    return ["ERR CMD"]


def main():
    store = new_store()
    hist = History()
    for raw in sys.stdin:
        line = raw.strip()
        if line == "":
            continue
        tokens = tokenize(line)
        word = tokens[0].upper()
        if word == "QUIT":
            break
        for out in handle(word, tokens[1:], store, hist):
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
