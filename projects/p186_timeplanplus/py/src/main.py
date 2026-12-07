"""Command dispatcher and stdin -> stdout execution loop."""

import sys

import history
import mutations
from analytics import format_plan, format_stats, format_top
from parser import parse_bounded, split_line
from store import new_state, restore_state

MUTATING = ('ADD_TASK', 'UPD_TASK', 'DEL_TASK', 'LOG', 'HABIT')


def invalid_arity():
    return 'ERR BAD_ARGS'


def command_plan(state, args):
    if len(args) != 1:
        return invalid_arity()
    budget, code = parse_bounded(args[0], 1, 100000)
    if code is not None:
        return 'ERR ' + code
    return format_plan(state, budget)


def command_top(state, args):
    if len(args) != 1:
        return invalid_arity()
    limit, code = parse_bounded(args[0], 1, 1000)
    if code is not None:
        return 'ERR ' + code
    return format_top(state, limit)


def command_stats(state, args):
    if len(args) != 0:
        return invalid_arity()
    return format_stats(state)


def command_undo(state, args):
    if len(args) != 0:
        return invalid_arity()
    return history.do_undo(state)


def command_redo(state, args):
    if len(args) != 0:
        return invalid_arity()
    return history.do_redo(state)


HANDLERS = {
    'ADD_TASK': mutations.do_add,
    'UPD_TASK': mutations.do_upd,
    'DEL_TASK': mutations.do_del,
    'LOG': mutations.do_log,
    'HABIT': mutations.do_habit,
    'PLAN': command_plan,
    'TOP': command_top,
    'STATS': command_stats,
    'UNDO': command_undo,
    'REDO': command_redo,
}


def run_command(state, tokens):
    verb = tokens[0]
    handler = HANDLERS.get(verb)
    if handler is None:
        return 'ERR BAD_CMD'
    args = tokens[1:]
    mutating = verb in MUTATING
    if mutating:
        history.push_snapshot(state)
    try:
        output = handler(state, args)
    except (ValueError, TypeError, KeyError):
        output = invalid_arity()
    if mutating and output.startswith('ERR'):
        snapshot = state['undo'].pop()
        restore_state(state, snapshot)
    elif mutating:
        state['redo'].clear()
    return output


def main():
    state = new_state()
    for line in sys.stdin:
        tokens = split_line(line)
        if len(tokens) == 0:
            continue
        if tokens[0] == 'QUIT':
            if len(tokens) != 1:
                print(invalid_arity())
                continue
            break
        print(run_command(state, tokens))
    return 0


if __name__ == '__main__':
    sys.exit(main())
