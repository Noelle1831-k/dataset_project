"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import store


def cmd_init(state, tokens):
    values = parser.parse_args(tokens, 3)
    if values is None:
        return ["ERR ARGS"]
    level = values[0]
    energy = values[1]
    stealth = values[2]
    if not parser.in_range(level, 1, 9):
        return ["ERR RANGE"]
    if not parser.in_range(energy, 1, 9999):
        return ["ERR RANGE"]
    if not parser.in_range(stealth, 0, 100):
        return ["ERR RANGE"]
    fresh = store.new_state()
    fresh["level"] = level
    fresh["energy"] = energy
    fresh["max_energy"] = energy
    fresh["stealth"] = stealth
    fresh["enemies"] = store.generate_enemies(level)
    for key in fresh:
        state[key] = fresh[key]
    return ["OK INIT enemies=%d" % len(state["enemies"])]


def cmd_engage(state, tokens):
    if len(tokens) != 3:
        return ["ERR ARGS"]
    enemy_id = parser.parse_int(tokens[1])
    if enemy_id is None:
        return ["ERR ARGS"]
    history.record(state)
    message = mutations.engage(state, enemy_id, tokens[2])
    if message.startswith("ERR"):
        state["history"].pop()
    return [message]


def cmd_move(state, tokens):
    values = parser.parse_args(tokens, 1)
    if values is None:
        return ["ERR ARGS"]
    history.record(state)
    message = mutations.move(state, values[0])
    if message.startswith("ERR"):
        state["history"].pop()
    return [message]


def dispatch(state, line):
    tokens = parser.tokenize(line)
    if len(tokens) == 0:
        return []
    verb = tokens[0]
    if verb == "INIT":
        return cmd_init(state, tokens)
    if state["level"] == 0:
        return ["ERR STATE"]
    if verb == "ENGAGE":
        return cmd_engage(state, tokens)
    if verb == "MOVE":
        return cmd_move(state, tokens)
    if verb == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        tick = history.undo(state)
        if tick is None:
            return ["ERR HISTORY"]
        return ["OK UNDO tick=%d" % tick]
    if verb == "QUERY":
        return query.dispatch(state, tokens, parser.parse_int)
    if verb == "STATS":
        return [analytics.stats_line(state)] if len(tokens) == 1 else ["ERR ARGS"]
    if verb == "STATE":
        return [analytics.state_line(state)] if len(tokens) == 1 else ["ERR ARGS"]
    return ["ERR CMD"]


def run():
    state = store.new_state()
    while True:
        line = sys.stdin.readline()
        if line == "":
            break
        tokens = parser.tokenize(line)
        if len(tokens) == 1 and tokens[0] == "QUIT":
            print("OK QUIT")
            break
        for output in dispatch(state, line):
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(run())
