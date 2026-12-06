"""stdin/stdout command dispatcher for the colony simulation."""

import sys

import analytics
import history
import mutations
import parser
import query
import store


def init_line(state):
    return ("OK INIT planet=%s pop=%d cap=%d metal=%d energy=%d food=%d science=%d"
            % (state.planet, state.pop, store.total_capacity(state),
               state.metal, state.energy, state.food, state.science))


def apply_mutation(state, history_list, action, callback):
    """Record a snapshot, run one mutation, and discard history on failure."""
    history.record(history_list, state, action)
    error = callback()
    if error is not None:
        history_list.pop()
        print(error)
        return False
    return True


def main():
    state = None
    history_list = []
    for raw_line in sys.stdin:
        tokens = parser.tokenize(raw_line)
        if not tokens:
            continue
        command = parser.command_name(tokens)
        if command == "QUIT":
            return 0
        if command == "INIT":
            if len(tokens) != 2:
                print("ERR ARGS")
                continue
            planet = parser.normalize_word(tokens[1])
            if not parser.is_planet(planet):
                print("ERR PLANET")
                continue
            state = store.State(planet)
            history.clear(history_list)
            print(init_line(state))
            continue
        if state is None:
            print("ERR INIT")
            continue
        if command == "BUILD":
            if len(tokens) != 2:
                print("ERR ARGS")
                continue
            type_id = parser.type_index(tokens[1])
            if type_id < 0:
                print("ERR TYPE")
                continue
            if apply_mutation(state, history_list, "BUILD",
                              lambda: mutations.build(state, type_id)):
                item = state.structures[-1]
                print("OK BUILD id=%d type=%s metal=%d energy=%d food=%d"
                      % (item["id"], store.type_name(item["type"]),
                         state.metal, state.energy, state.food))
        elif command == "UPGRADE":
            if len(tokens) != 2:
                print("ERR ARGS")
                continue
            structure_id = parser.parse_integer(tokens[1])
            if structure_id is None:
                print("ERR ARGS")
                continue
            item = store.find_structure(state, structure_id)
            if apply_mutation(state, history_list, "UPGRADE",
                              lambda: mutations.upgrade(state, structure_id)):
                print("OK UPGRADE id=%d type=%s level=%d metal=%d energy=%d"
                      % (structure_id, store.type_name(item["type"]),
                         item["level"], state.metal, state.energy))
        elif command == "DEMOLISH":
            if len(tokens) != 2:
                print("ERR ARGS")
                continue
            structure_id = parser.parse_integer(tokens[1])
            if structure_id is None:
                print("ERR ARGS")
                continue
            item = store.find_structure(state, structure_id)
            kind = store.type_name(item["type"]) if item is not None else "NONE"
            if apply_mutation(state, history_list, "DEMOLISH",
                              lambda: mutations.demolish(state, structure_id)):
                print("OK DEMOLISH id=%d type=%s metal=%d energy=%d food=%d"
                      % (structure_id, kind, state.metal, state.energy,
                         state.food))
        elif command == "STEP":
            if len(tokens) != 2:
                print("ERR ARGS")
                continue
            ticks = parser.parse_integer(tokens[1])
            if ticks is None:
                print("ERR ARGS")
                continue
            if ticks < 1 or ticks > 50:
                print("ERR RANGE")
                continue
            history.record(history_list, state, "STEP")
            mutations.advance(state, ticks)
            print("OK STEP ticks=%d tick=%d pop=%d cap=%d metal=%d energy=%d "
                  "food=%d science=%d alerts=%d"
                  % (ticks, state.tick, state.pop,
                     store.total_capacity(state), state.metal, state.energy,
                     state.food, state.science, state.alerts))
        elif command == "QUERY":
            handle_query(state, tokens)
        elif command == "UNDO":
            if len(tokens) != 1:
                print("ERR ARGS")
                continue
            result = history.undo(history_list)
            if result is None:
                print("ERR UNDO")
                continue
            action, restored = result
            state = restored
            print("OK UNDO action=%s" % action)
        else:
            print("ERR CMD")
    return 0


def handle_query(state, tokens):
    if len(tokens) < 2:
        print("ERR ARGS")
        return
    mode = parser.normalize_word(tokens[1])
    if mode == "STATE":
        if len(tokens) != 2:
            print("ERR ARGS")
        else:
            print(query.state_line(state))
    elif mode == "ALL":
        if len(tokens) != 2:
            print("ERR ARGS")
        else:
            for line in query.list_lines(state):
                print(line)
    elif mode == "TYPE":
        if len(tokens) != 3:
            print("ERR ARGS")
            return
        type_id = parser.type_index(tokens[2])
        if type_id < 0:
            print("ERR TYPE")
        else:
            for line in query.list_lines(state, type_id):
                print(line)
    elif mode == "GET":
        if len(tokens) != 3:
            print("ERR ARGS")
            return
        structure_id = parser.parse_integer(tokens[2])
        if structure_id is None:
            print("ERR ARGS")
            return
        item = query.lookup(state, structure_id)
        if item is None:
            print("ERR ID")
        else:
            print(query.format_structure(item))
    elif mode == "TOP":
        if len(tokens) != 3:
            print("ERR ARGS")
            return
        limit = parser.parse_integer(tokens[2])
        if limit is None:
            print("ERR ARGS")
            return
        if limit < 1 or limit > store.MAX_STRUCTURES:
            print("ERR RANGE")
            return
        for line in query.top_lines(state, limit):
            print(line)
    elif mode == "STATS":
        if len(tokens) != 2:
            print("ERR ARGS")
        else:
            print(query.stats_line(state))
    else:
        print("ERR ARGS")


if __name__ == "__main__":
    sys.exit(main())
