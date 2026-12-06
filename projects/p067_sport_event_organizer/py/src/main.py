import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store as store_mod


def fail(code):
    print("ERR " + code)


def parse_fields(fields, position):
    return parser.parse_int(fields[position])


def handle_add(fields, state, journal):
    if len(fields) != 6:
        fail("SYNTAX")
        return
    event_id = parse_fields(fields, 1)
    date = parse_fields(fields, 3)
    capacity = parse_fields(fields, 5)
    if event_id is None or date is None or capacity is None:
        fail("SYNTAX")
        return
    if not parser.valid_word(fields[2]) or not parser.valid_word(fields[4]):
        fail("ARG")
        return
    if not parser.in_range(event_id, 1, 999999):
        fail("ARG")
        return
    if not parser.in_range(date, 1, 99991231):
        fail("ARG")
        return
    if not parser.in_range(capacity, 1, 1000):
        fail("ARG")
        return
    code = mutations.add_event(
        state, event_id, fields[2], date, fields[4], capacity
    )
    if code is not None:
        fail(code)
        return
    journal.record_add(event_id)
    print("OK")


def handle_register(fields, state, journal):
    if len(fields) != 4:
        fail("SYNTAX")
        return
    event_id = parse_fields(fields, 1)
    team_id = parse_fields(fields, 2)
    players = parse_fields(fields, 3)
    if event_id is None or team_id is None or players is None:
        fail("SYNTAX")
        return
    if not parser.in_range(event_id, 1, 999999) or not parser.in_range(
        team_id, 1, 999999
    ):
        fail("ARG")
        return
    if not parser.in_range(players, 1, 100):
        fail("ARG")
        return
    code = mutations.register_team(state, event_id, team_id, players)
    if code is not None:
        fail(code)
        return
    journal.record_register(event_id, team_id, players)
    print("OK")


def handle_assign(fields, state, journal):
    if len(fields) != 3:
        fail("SYNTAX")
        return
    event_id = parse_fields(fields, 1)
    if event_id is None:
        fail("SYNTAX")
        return
    if not parser.valid_word(fields[2]):
        fail("ARG")
        return
    if not parser.in_range(event_id, 1, 999999):
        fail("ARG")
        return
    code = mutations.assign_referee(state, event_id, fields[2])
    if code is not None:
        fail(code)
        return
    journal.record_assign(event_id)
    print("OK")


def handle_result(fields, state, journal):
    if len(fields) != 4:
        fail("SYNTAX")
        return
    event_id = parse_fields(fields, 1)
    home = parse_fields(fields, 2)
    away = parse_fields(fields, 3)
    if event_id is None or home is None or away is None:
        fail("SYNTAX")
        return
    if not parser.in_range(event_id, 1, 999999):
        fail("ARG")
        return
    if not parser.in_range(home, 0, 1000) or not parser.in_range(away, 0, 1000):
        fail("ARG")
        return
    code = mutations.record_result(state, event_id, home, away)
    if code is not None:
        fail(code)
        return
    journal.record_result(event_id)
    print("OK")


def handle_remove(fields, state, journal):
    if len(fields) != 2:
        fail("SYNTAX")
        return
    event_id = parse_fields(fields, 1)
    if event_id is None:
        fail("SYNTAX")
        return
    if not parser.in_range(event_id, 1, 999999):
        fail("ARG")
        return
    code, snapshot = mutations.remove_event(state, event_id)
    if code is not None:
        fail(code)
        return
    journal.record_remove(snapshot)
    print("OK")


def handle_list(fields, state):
    if len(fields) not in (2, 3):
        fail("SYNTAX")
        return
    mode = fields[1].upper()
    argument = None
    if mode == "ALL":
        if len(fields) != 2:
            fail("SYNTAX")
            return
    elif mode in ("SPORT", "DATE", "LOC"):
        if len(fields) != 3:
            fail("SYNTAX")
            return
        if mode == "DATE":
            argument = parser.parse_int(fields[2])
            if argument is None:
                fail("SYNTAX")
                return
            if not parser.in_range(argument, 1, 99991231):
                fail("ARG")
                return
        else:
            if not parser.valid_word(fields[2]):
                fail("ARG")
                return
            argument = fields[2]
    else:
        fail("ARG")
        return
    indices = query.filter_events(state, mode, argument)
    indices = ranking.sort_indices(state, indices)
    print("LIST count=" + str(len(indices)))
    query.print_events(state, indices)


def run_command(fields, state, journal, initialized):
    command = fields[0].upper()
    if command == "ADD_EVENT":
        handle_add(fields, state, journal)
    elif command == "REGISTER":
        handle_register(fields, state, journal)
    elif command == "ASSIGN":
        handle_assign(fields, state, journal)
    elif command == "RESULT":
        handle_result(fields, state, journal)
    elif command == "REMOVE":
        handle_remove(fields, state, journal)
    elif command == "LIST":
        handle_list(fields, state)
    elif command == "STATS":
        if len(fields) != 1:
            fail("SYNTAX")
        else:
            analytics.print_stats(state)
    elif command == "UNDO":
        if len(fields) != 1:
            fail("SYNTAX")
        elif not journal.undo(state):
            fail("EMPTY")
        else:
            print("OK")
    else:
        fail("UNKNOWN")


def main():
    state = store_mod.Store()
    journal = history.History()
    initialized = False
    for line in sys.stdin:
        fields = parser.parse_line(line.strip())
        if not fields:
            continue
        command = fields[0].upper()
        if command == "QUIT":
            if len(fields) == 1:
                break
            fail("SYNTAX")
            continue
        if command == "INIT":
            if len(fields) != 1:
                fail("SYNTAX")
                continue
            state.reset()
            journal.clear()
            initialized = True
            print("OK")
            continue
        if not initialized:
            fail("INIT")
            continue
        run_command(fields, state, journal, initialized)
    return 0


if __name__ == "__main__":
    sys.exit(main())
