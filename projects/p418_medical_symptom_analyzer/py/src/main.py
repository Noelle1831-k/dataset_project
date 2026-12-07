"""stdin/stdout command router for the medical symptom analyzer."""

import sys

from analytics import global_stats, patient_stats
from history import History
from mutations import add_condition, analyze, delete_condition, update_condition
from parser import ParseError, parse_case_id, parse_int
from query import list_conditions
from store import Store


def dispatch(store, history, command, args):
    """Execute one parsed command and return output lines."""
    if command == "ADD_COND":
        return add_condition(store, history, args)
    if command == "UPDATE_COND":
        return update_condition(store, history, args)
    if command == "DEL_COND":
        return delete_condition(store, history, args)
    if command == "ANALYZE":
        return analyze(store, history, args)
    if command == "LIST":
        return list_conditions(store, args)
    if command == "STATS":
        if len(args) == 0:
            return [global_stats(store)]
        if len(args) == 1:
            return [patient_stats(store, parse_case_id(args[0]))]
        raise ParseError("SYNTAX")
    if command == "HISTORY":
        if len(args) == 0:
            limit = 10
        elif len(args) == 1:
            limit = parse_int(args[0], 0, 100)
        else:
            raise ParseError("SYNTAX")
        actions = history.recent(limit)
        lines = []
        for action in actions:
            lines.append("ACT %d %s %s" % (action.seq, action.kind, action.entity))
        lines.append("END %d" % len(actions))
        return lines
    if command == "UNDO":
        if len(args) != 0:
            raise ParseError("SYNTAX")
        action = history.undo(store)
        if action is None:
            raise ParseError("NO_HISTORY")
        return ["UNDO %s %s" % (action.kind, action.entity)]
    raise ParseError("UNKNOWN_CMD")


def run():
    """Read lines until EOF or QUIT, isolating every protocol failure."""
    store = Store()
    history = History()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        if line.upper() == "QUIT":
            break
        fields = line.split()
        command = fields[0].upper()
        args = fields[1:]
        try:
            lines = dispatch(store, history, command, args)
            for output in lines:
                print(output)
        except ParseError as error:
            print("ERR " + error.code)


if __name__ == "__main__":
    run()
