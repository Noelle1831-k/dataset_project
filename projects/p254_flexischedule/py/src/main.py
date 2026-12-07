"""FlexiSchedule CLI router and stdin->stdout execution loop."""
import sys
import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from parser import split_cmd
from store import Store
from history import History
from mutations import dispatch_mutation, is_mutation
from query import run_query
from ranking import render_plan, top_k
from analytics import stats_line, hist_line, load_ratio


def handle(store, hist, cmd, args):
    if is_mutation(cmd):
        return [dispatch_mutation(store, hist, cmd, args)]
    if cmd == "SCHEDULE":
        if len(args) != 0:
            return ["ERR E_ARG"]
        return render_plan(store)
    if cmd == "UNDO":
        if len(args) != 0:
            return ["ERR E_ARG"]
        return [hist.undo(store)]
    if cmd == "QUERY":
        return run_query(store, args)
    if cmd == "STATS":
        if len(args) == 0:
            return [stats_line(store)]
        if len(args) == 1 and args[0].upper() == "LOAD":
            return load_ratio(store)
        return ["ERR E_ARG"]
    if cmd == "HIST":
        if len(args) != 0:
            return ["ERR E_ARG"]
        return [hist_line(store, hist)]
    if cmd == "TOPK":
        if len(args) != 1:
            return ["ERR E_ARG"]
        val = 0
        body = args[0]
        if body == "" or (body[0] == "-" and body[1:] == ""):
            return ["ERR E_ARG"]
        for ch in body.lstrip("-"):
            if ch < "0" or ch > "9":
                return ["ERR E_ARG"]
        if body[0] == "-":
            return ["ERR E_ARG"]
        val = int(body)
        picked = top_k(store, val)
        lines = ["K %d" % len(picked)]
        for task in picked:
            lines.append("T %d %s %d %d %d" % (task.tid, task.name, task.dur, task.prio, task.fixed))
        return lines
    return ["ERR E_CMD"]


def run(lines):
    store = Store()
    hist = History()
    out = []
    for line in lines:
        stripped = line.strip()
        if stripped == "":
            continue
        if stripped.upper() == "QUIT":
            break
        cmd, args = split_cmd(stripped)
        if cmd is None:
            continue
        result = handle(store, hist, cmd, args)
        for item in result:
            out.append(item)
    return out


def main():
    data = sys.stdin.read()
    lines = data.splitlines()
    out = run(lines)
    if len(out) > 0:
        print("\n".join(out))
    return 0


if __name__ == "__main__":
    sys.exit(main())
