"""StaffMaster stdin/stdout command router and game loop."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from analytics import filter_line, state_line, stats_line, tick_line
from history import History
from mutations import act, fire, hire, tick
from parser import CommandError, parse_int, parse_task, split_line
from query import filter_employees
from ranking import top_line
from store import State, fresh_state


def mutate(state, history, label, operation):
    snap = history.make_snapshot(state, label)
    try:
        result = operation()
    except CommandError:
        raise
    history.push(snap)
    return result


def handle_report(state, words):
    if len(words) < 2:
        raise CommandError("ARG")
    mode = words[1].upper()
    if mode == "STATE":
        if len(words) != 2:
            raise CommandError("ARG")
        return state_line(state)
    if mode == "STATS":
        if len(words) != 2:
            raise CommandError("ARG")
        return stats_line(state)
    if mode == "TOP":
        if len(words) != 3:
            raise CommandError("ARG")
        count = parse_int(words[2], 1, 200)
        return top_line(state, count)
    if mode == "FILTER":
        if len(words) != 5:
            raise CommandError("ARG")
        found = filter_employees(state, words[2], words[3], words[4])
        return filter_line(found)
    raise CommandError("REPORT")


def route(state, history, words):
    command = words[0].upper()
    if command == "INIT":
        if len(words) != 3:
            raise CommandError("ARG")
        capacity = parse_int(words[1], 1, 200)
        budget = parse_int(words[2], 0, 1000000)
        new_state = fresh_state(capacity, budget)
        state.__dict__.update(new_state.__dict__)
        history.reset()
        return "OK INIT " + str(capacity) + " " + str(budget)
    if not state.ready:
        raise CommandError("STATE")
    if command == "HIRE":
        args = words[1:]
        eid = mutate(state, history, "HIRE", lambda: hire(state, args))
        return "OK HIRE " + eid
    if command == "ACT":
        if len(words) < 4:
            raise CommandError("ARG")
        eid = words[1]
        action = words[2].lower()
        args = words[3:]
        mutate(state, history, "ACT", lambda: act(state, eid, action, args))
        return "OK ACT " + eid + " " + action
    if command == "FIRE":
        if len(words) != 2:
            raise CommandError("ARG")
        eid = mutate(state, history, "FIRE", lambda: fire(state, words[1]))
        return "OK FIRE " + eid
    if command == "TICK":
        if len(words) != 2:
            raise CommandError("ARG")
        weeks = parse_int(words[1], 1, 52)
        payroll = mutate(state, history, "TICK", lambda: tick(state, weeks))
        return tick_line(state, payroll)
    if command == "UNDO":
        if len(words) != 1:
            raise CommandError("ARG")
        label = history.restore(state)
        return "OK UNDO " + label
    if command == "REPORT":
        return handle_report(state, words)
    raise CommandError("CMD")


def main():
    state = State()
    history = History()
    for line in sys.stdin:
        words = split_line(line)
        if not words:
            continue
        if words[0].upper() == "QUIT":
            break
        try:
            print(route(state, history, words))
        except CommandError as error:
            print("ERR " + error.code)
        except Exception:
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    sys.exit(main())
