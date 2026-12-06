import sys

import analytics
import history as history_mod
import mutations
import parser
import query
import ranking
import store


def handle(tokens, state, history):
    command = tokens[0]
    if command == "INIT":
        parser.require_count(tokens, 2)
        capacity = parser.parse_bounded(tokens[1], 1, store.MAX_CAPACITY)
        store.reset_state(state, capacity)
        history.clear()
        print("OK init {}".format(capacity))
        return True
    if not state.initialized:
        print("ERR STATE")
        return True
    if command == "ADD":
        parser.require_count(tokens, 6)
        rid = parser.parse_racer_id(tokens[1])
        name = tokens[2]
        if not parser.valid_name(name):
            raise parser.ParseError("SYNTAX")
        speed = parser.parse_bounded(tokens[3], 100, 400)
        handling = parser.parse_bounded(tokens[4], 0, 10)
        stamina = parser.parse_bounded(tokens[5], 0, 100)
        code = store.can_add(state, rid)
        if code is not None:
            print("ERR {}".format(code))
            return True
        history.record(state, "ADD")
        mutations.add_racer(state, rid, name, speed, handling, stamina)
        print("OK add {}".format(rid))
    elif command == "DEL":
        parser.require_count(tokens, 2)
        rid = parser.parse_racer_id(tokens[1])
        if store.find_racer(state, rid) is None:
            print("ERR NOTFOUND")
            return True
        history.record(state, "DEL")
        mutations.delete_racer(state, rid)
        print("OK del {}".format(rid))
    elif command == "STEP":
        parser.require_count(tokens, 2)
        ticks = parser.parse_bounded(tokens[1], 1, 200)
        history.record(state, "STEP")
        mutations.step_race(state, ticks)
        top = ranking.leader(state)
        leader_id = top.rid if top is not None else "-"
        finished = ranking.finished_count(state)
        print("OK step {} finished={} leader={}".format(ticks, finished, leader_id))
    elif command == "QUERY":
        if len(tokens) < 2:
            raise parser.ParseError("SYNTAX")
        if tokens[1] == "ALL":
            minimum = 0
            if len(tokens) == 3:
                minimum = parser.parse_bounded(tokens[2], 0, 1000000000)
            elif len(tokens) != 2:
                raise parser.ParseError("SYNTAX")
            query.query_all(state, minimum)
        else:
            parser.require_count(tokens, 2)
            rid = parser.parse_racer_id(tokens[1])
            racer = query.query_one(state, rid)
            if racer is None:
                print("ERR NOTFOUND")
            else:
                query.print_racer(racer)
    elif command == "RANK":
        parser.require_count(tokens, 2)
        limit = parser.parse_bounded(tokens[1], 1, store.MAX_CAPACITY)
        ranking.print_rank(state, limit)
    elif command == "UNDO":
        parser.require_count(tokens, 1)
        if history.is_empty():
            print("ERR EMPTY")
        else:
            kind = history.undo(state)
            print("OK undo {}".format(kind))
    elif command == "STATS":
        parser.require_count(tokens, 1)
        analytics.print_stats(state)
    elif command == "QUIT":
        parser.require_count(tokens, 1)
        return False
    else:
        print("ERR UNKNOWN")
    return True


def main():
    state = store.new_state()
    history = history_mod.History()
    for line in sys.stdin:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        try:
            if not handle(tokens, state, history):
                break
        except parser.ParseError as error:
            print("ERR {}".format(error.code))
    return 0


if __name__ == "__main__":
    sys.exit(main())
