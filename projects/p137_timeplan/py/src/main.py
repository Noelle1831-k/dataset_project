"""TimePlan CLI dispatcher and stdin-to-stdout execution loop."""

import sys

import analytics
import mutations
import parser
import query
import ranking
import store
import history


def task_arguments(tokens):
    """Validate the four positional fields shared by ADD and UPDATE."""
    if len(tokens) != 5:
        return None
    task_id = parser.parse_int(tokens[1])
    deadline = parser.parse_int(tokens[2])
    duration = parser.parse_int(tokens[3])
    priority = parser.parse_int(tokens[4])
    if not parser.valid_id(task_id):
        return None
    if deadline is None or deadline < 0:
        return None
    if duration is None or duration < 1 or duration > 1440:
        return None
    if priority is None or priority < 1 or priority > 10:
        return None
    return task_id, deadline, duration, priority


def single_id(tokens):
    """Parse one command carrying only a task identifier."""
    if len(tokens) != 2:
        return None
    value = parser.parse_int(tokens[1])
    return value if parser.valid_id(value) else None


def dispatch(bank, tokens):
    """Handle one tokenized command and return output rows."""
    command = tokens[0].upper()
    if command == "ADD":
        fields = task_arguments(tokens)
        if fields is None:
            return ["ERR ARG"]
        error = mutations.add_task(bank, *fields)
        if error is not None:
            return ["ERR " + error]
        return ["OK ADD %d" % fields[0]]
    if command == "UPDATE":
        fields = task_arguments(tokens)
        if fields is None:
            return ["ERR ARG"]
        error = mutations.update_task(bank, *fields)
        if error is not None:
            return ["ERR " + error]
        return ["OK UPD %d" % fields[0]]
    if command in ("DELETE", "COMPLETE"):
        task_id = single_id(tokens)
        if task_id is None:
            return ["ERR ARG"]
        if command == "DELETE":
            error = mutations.delete_task(bank, task_id)
            label = "DEL"
        else:
            error = mutations.complete_task(bank, task_id)
            label = "COMP"
        if error is not None:
            return ["ERR " + error]
        return ["OK %s %d" % (label, task_id)]
    if command == "UNDO":
        if len(tokens) > 2:
            return ["ERR SYNTAX"]
        count = 1
        if len(tokens) == 2:
            parsed = parser.parse_int(tokens[1])
            if parsed is None or parsed < 1 or parsed > 100:
                return ["ERR ARG"]
            count = parsed
        if not history.undo(bank, count):
            return ["ERR NO_HISTORY"]
        return ["OK UNDO %d" % count]
    if command == "LIST":
        if len(tokens) < 2 or not parser.valid_mode(tokens[1]):
            return ["ERR ARG"]
        span = parser.parse_range(tokens)
        if span is None:
            return ["ERR ARG"]
        return query.list_rows(bank, tokens[1].lower(), span[0], span[1])
    if command == "SCHEDULE":
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        horizon = parser.parse_int(tokens[1])
        if horizon is None or horizon < 0:
            return ["ERR ARG"]
        return schedule_rows(bank, horizon)
    if command == "STATS":
        if len(tokens) > 2:
            return ["ERR SYNTAX"]
        now = 0
        if len(tokens) == 2:
            now = parser.parse_int(tokens[1])
            if now is None or now < 0:
                return ["ERR ARG"]
        return analytics.stats_rows(bank, now)
    return ["ERR SYNTAX"]


def schedule_rows(bank, horizon):
    """Greedily pack ordered open tasks into one contiguous timeline."""
    rows = []
    cursor = 0
    scheduled = 0
    for task in ranking.schedule_order(bank.tasks):
        finish = cursor + task.duration
        if finish > horizon:
            rows.append("SKIP %d WINDOW" % task.id)
            continue
        if finish > task.deadline:
            rows.append("SKIP %d DEADLINE" % task.id)
            continue
        rows.append("SCHED %d %d %d" % (task.id, cursor, finish))
        cursor = finish
        scheduled += 1
    rows.append("END %d" % scheduled)
    return rows


def main():
    """Read commands until EOF or QUIT; every line produces output."""
    bank = store.Store()
    for line in sys.stdin:
        tokens = parser.tokenize(line)
        if len(tokens) == 0:
            continue
        if tokens[0].upper() == "QUIT":
            break
        for row in dispatch(bank, tokens):
            print(row)
    return 0


if __name__ == "__main__":
    sys.exit(main())
