"""TaskMaster command router and stdin-to-stdout execution loop."""

import sys
import parser
import mutations
import query
import analytics
import history as history_mod
from store import Store

def execute(tokens, store, history):
    cmd = tokens[0]
    if cmd == "ADD":
        if len(tokens) != 6:
            return ["ERR SYNTAX"]
        tid = parser.parse_int(tokens[1], 1, parser.MAX_ID)
        if tid is None:
            return ["ERR ID"]
        name = tokens[2]
        priority = parser.parse_int(tokens[3], 1, 5)
        duration = parser.parse_int(tokens[4], 1, parser.MAX_DURATION)
        deadline = parser.parse_int(tokens[5], 1, parser.MAX_DEADLINE)
        if not parser.is_name(name) or priority is None or duration is None or deadline is None:
            return ["ERR ARG"]
        snapshot = store.snapshot()
        code = mutations.add_task(store, tid, name, priority, duration, deadline)
        if code is not None:
            return ["ERR " + code]
        history.record(snapshot)
        return ["OK ADD %d" % tid]
    if cmd == "UPDATE":
        if len(tokens) != 5:
            return ["ERR SYNTAX"]
        tid = parser.parse_int(tokens[1], 1, parser.MAX_ID)
        if tid is None:
            return ["ERR ID"]
        priority = parser.parse_int(tokens[2], 1, 5)
        duration = parser.parse_int(tokens[3], 1, parser.MAX_DURATION)
        deadline = parser.parse_int(tokens[4], 1, parser.MAX_DEADLINE)
        if priority is None or duration is None or deadline is None:
            return ["ERR ARG"]
        snapshot = store.snapshot()
        code = mutations.update_task(store, tid, priority, duration, deadline)
        if code is not None:
            return ["ERR " + code]
        history.record(snapshot)
        return ["OK UPDATE %d" % tid]
    if cmd == "DONE":
        if len(tokens) != 3:
            return ["ERR SYNTAX"]
        tid = parser.parse_int(tokens[1], 1, parser.MAX_ID)
        if tid is None:
            return ["ERR ID"]
        actual = parser.parse_int(tokens[2], 0, 1440)
        if actual is None:
            return ["ERR ARG"]
        snapshot = store.snapshot()
        code = mutations.done_task(store, tid, actual)
        if code is not None:
            return ["ERR " + code]
        history.record(snapshot)
        return ["OK DONE %d %d" % (tid, actual)]
    if cmd == "DEL":
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        tid = parser.parse_int(tokens[1], 1, parser.MAX_ID)
        if tid is None:
            return ["ERR ID"]
        snapshot = store.snapshot()
        code = mutations.delete_task(store, tid)
        if code is not None:
            return ["ERR " + code]
        history.record(snapshot)
        return ["OK DEL %d" % tid]
    if cmd == "UNDO":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        frame = history.undo()
        if frame is None:
            return ["ERR EMPTY"]
        store.restore(frame)
        return ["OK UNDO"]
    if cmd == "LIST":
        if len(tokens) != 3:
            return ["ERR SYNTAX"]
        mode = tokens[1]
        limit = parser.parse_int(tokens[2], 1, 100)
        if not parser.is_mode(mode):
            return ["ERR ARG"]
        if limit is None:
            return ["ERR ARG"]
        selected = query.list_tasks(store, mode, limit)
        lines = []
        for task in selected:
            lines.append("TASK %d %s %d %d %d %s %d %d" % (
                task.tid, task.name, task.priority, task.duration,
                task.deadline, parser.status_token(task.status),
                task.start, task.finish))
        lines.append("COUNT %d" % len(selected))
        return lines
    if cmd == "SCHED":
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        start = parser.parse_int(tokens[1], 0, parser.MAX_DEADLINE)
        if start is None:
            return ["ERR ARG"]
        snapshot = store.snapshot()
        slots, missed, cursor = mutations.schedule_tasks(store, start)
        if len(slots) > 0:
            history.record(snapshot)
        lines = []
        for task in slots:
            lines.append("SLOT %d %d %d" % (task.tid, task.start, task.finish))
        lines.append("SCHEDULED %d MISSED %d END %d" % (len(slots), missed, cursor))
        return lines
    if cmd == "STATS":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        return analytics.stats_lines(store.tasks)
    return ["ERR SYNTAX"]

def main():
    store = Store()
    history = history_mod.History()
    for line in sys.stdin:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                break
            print("ERR SYNTAX")
            continue
        try:
            for output in execute(tokens, store, history):
                print(output)
        except (ValueError, TypeError, OverflowError):
            print("ERR ARG")

if __name__ == "__main__":
    main()
