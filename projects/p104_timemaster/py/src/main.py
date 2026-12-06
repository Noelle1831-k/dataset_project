"""Command router and stdin-to-stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def err_lines(code):
    return ["ERR " + code]


def dispatch(db, tokens):
    cmd = tokens[0]
    args = tokens[1:]
    if cmd == "ADD":
        problem = mutations.add_task(db, args)
        if problem is not None:
            return err_lines(problem)
        return ["OK ADDED %s %d" % (args[0], store.task_count(db))]
    if cmd == "UPDATE":
        problem = mutations.update_task(db, args)
        if problem is not None:
            return err_lines(problem)
        return ["OK UPDATED %s %d" % (args[0], store.task_count(db))]
    if cmd == "DEL":
        problem = mutations.delete_task(db, args)
        if problem is not None:
            return err_lines(problem)
        return ["OK DELETED %s %d" % (args[0], store.task_count(db))]
    if cmd == "LIST":
        if len(args) != 1:
            return err_lines("ARGS")
        minimum = parser.parse_ranged(args[0], 1, 5)
        if minimum is None:
            return err_lines("RANGE")
        picked = query.filter_tasks(db, minimum)
        lines = ["LIST %d" % len(picked)]
        for task in picked:
            lines.append("TASK %s %d %d %d %s" % (task["id"], task["priority"], task["duration"], task["slot"], task["name"]))
        return lines
    if cmd == "SCHEDULE":
        if len(args) != 0:
            return err_lines("ARGS")
        items, makespan = query.plan(db)
        lines = ["SCHEDULE %d %d" % (len(items), makespan)]
        for item in items:
            lines.append("ITEM %s %d %d" % (item[0], item[1], item[2]))
        return lines
    if cmd == "TOP":
        if len(args) != 1:
            return err_lines("ARGS")
        limit = parser.parse_ranged(args[0], 1, 64)
        if limit is None:
            return err_lines("RANGE")
        rows = ranking.top_k(db, limit)
        lines = ["TOP %d" % len(rows)]
        for position, task in ranking.rank_rows(rows):
            lines.append("RANK %d %s %d %d" % (position, task["id"], task["priority"], task["duration"]))
        return lines
    if cmd == "UNDO":
        if len(args) != 1:
            return err_lines("ARGS")
        count = parser.parse_int(args[0])
        if count is None:
            return err_lines("RANGE")
        problem, done = history.undo(db, count)
        if problem is not None:
            return err_lines(problem)
        return ["OK UNDO %d %d" % (done, store.task_count(db))]
    if cmd == "STATS":
        if len(args) != 0:
            return err_lines("ARGS")
        return analytics.stats_lines(db)
    return err_lines("UNKNOWN")


def run(stream):
    db = store.new_store()
    for raw in stream:
        line = raw.strip()
        if line == "":
            continue
        tokens = parser.split_tokens(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for out in dispatch(db, tokens):
            print(out)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
