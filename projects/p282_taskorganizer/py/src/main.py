"""stdin -> stdout command loop and dispatcher."""

import sys

from analytics import stats_lines
from history import Journal
from mutations import handle_add, handle_delete, handle_progress, handle_update
from parser import parse_int, split_line
from query import select_tasks, task_row
from ranking import plan_slots, rank_tasks, score_of
from store import Store


def run_undo(store, journal):
    tid = journal.undo(store)
    if tid is None:
        return ["ERR UNDERFLOW"]
    return ["OK UNDO " + tid]


def run_list(store, args):
    ok, picked = select_tasks(store, args)
    if not ok:
        return [picked]
    lines = ["COUNT " + str(len(picked))]
    for task in picked:
        lines.append(task_row(task))
    return lines


def run_rank(store, args):
    if len(args) != 1:
        return ["ERR ARG"]
    ok, limit = parse_int(args[0])
    if not ok:
        return ["ERR SYNTAX"]
    if limit < 1 or limit > 100:
        return ["ERR RANGE"]
    ordered = rank_tasks(store, limit)
    lines = ["COUNT " + str(len(ordered))]
    position = 1
    for task in ordered:
        lines.append(str(position) + " " + task["id"] + " " + str(score_of(task)))
        position += 1
    return lines


def run_plan(store, args):
    if args:
        return ["ERR ARG"]
    plan = plan_slots(store)
    lines = ["PLAN " + str(len(plan))]
    for entry in plan:
        tid, eff_start, eff_end, slack = entry
        lines.append("{} {} {} {}".format(tid, eff_start, eff_end, slack))
    return lines


def dispatch(store, journal, tokens):
    command = tokens[0]
    args = tokens[1:]
    if command == "ADD":
        ok, text = handle_add(store, journal, args)
    elif command == "UPD":
        ok, text = handle_update(store, journal, args)
    elif command == "PROG":
        ok, text = handle_progress(store, journal, args)
    elif command == "DEL":
        ok, text = handle_delete(store, journal, args)
    elif command == "UNDO":
        return run_undo(store, journal) if not args else ["ERR ARG"]
    elif command == "LIST":
        return run_list(store, args)
    elif command == "RANK":
        return run_rank(store, args)
    elif command == "PLAN":
        return run_plan(store, args)
    elif command == "STATS":
        return stats_lines(store) if not args else ["ERR ARG"]
    else:
        return ["ERR SYNTAX"]
    return [text]


def main():
    store = Store()
    journal = Journal()
    for line in sys.stdin:
        tokens = split_line(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for out in dispatch(store, journal, tokens):
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
