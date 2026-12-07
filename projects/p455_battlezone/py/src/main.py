"""BattleZone stdin-to-stdout command dispatcher."""

import sys

from parser import EngineError, expect_args, parse_command
import analytics
import history as journal
import mutations
import query
import ranking
import store

MUTATORS = {
    "DEPLOY": mutations.deploy,
    "DROP": mutations.drop,
    "MOVE": mutations.move,
    "FIRE": mutations.fire,
}


def action_label(command, args):
    text = " ".join(args)
    return command if not text else command + " " + text


def handle_line(state, undo_log, line):
    """Execute one request and return False only for a valid QUIT."""
    command, args = parse_command(line)
    if not command:
        return True
    if command == "QUIT":
        expect_args(args, 0)
        return False
    if command == "INIT":
        message = mutations.init_arena(state, args)
        undo_log.clear()
        print(message)
        return True
    if command == "UNDO":
        expect_args(args, 0)
        store.require_ready(state)
        restored_action = undo_log.replay(state)
        if restored_action is None:
            raise EngineError("EMPTY")
        print("OK UNDO " + restored_action)
        return True
    if command in MUTATORS:
        snapshot = store.clone_state(state)
        message = MUTATORS[command](state, args)
        undo_log.record(snapshot, action_label(command, args))
        print(message)
        return True
    if command == "QUERY":
        print(query.query_tank(state, args))
    elif command == "RANK":
        print(ranking.rank_tanks(state, args))
    elif command == "STATS":
        print(analytics.arena_stats(state, args))
    else:
        raise EngineError("SYNTAX")
    return True


def main():
    state = store.new_state()
    undo_log = journal.History()
    for line in sys.stdin:
        try:
            if not handle_line(state, undo_log, line):
                break
        except EngineError as error:
            print("ERR " + error.code)
    return 0


if __name__ == "__main__":
    sys.exit(main())
