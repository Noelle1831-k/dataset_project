"""stdin -> stdout command loop and dispatcher."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(state, tokens):
    command = tokens[0].upper()
    if command == "RESCUE":
        return mutations.rescue(state, tokens)
    if command == "CARE":
        return mutations.care(state, tokens)
    if command == "MOVE":
        return mutations.move(state, tokens)
    if command == "RELEASE":
        return mutations.release(state, tokens)
    if command == "UNDO":
        return history.undo(state)
    if command == "LIST":
        return query.list_animals(state, tokens)
    if command == "TOP":
        return ranking.top(state, tokens)
    if command == "STATS":
        return analytics.stats(state, tokens)
    return "ERR UNKNOWN"


def run(lines):
    state = store.new_state()
    output = []
    for raw in lines:
        tokens = parser.tokenize(raw)
        if not tokens:
            continue
        command = tokens[0].upper()
        if command == "QUIT":
            output.append("BYE " + str(state["steps"]))
            break
        if command == "INIT":
            if len(tokens) != 3:
                output.append("ERR ARGS")
                continue
            capacity = parser.parse_range(tokens[1], 1, 50)
            food = parser.parse_range(tokens[2], 0, 500)
            if capacity is None or food is None:
                output.append("ERR RANGE")
                continue
            state = store.init_state(capacity, food)
            output.append("OK INIT " + str(capacity) + " " + str(food))
            continue
        if not state["initialized"]:
            output.append("ERR NOT_INIT")
            continue
        result = dispatch(state, tokens)
        output.append(result)
    return "\n".join(output)


def main():
    data = sys.stdin.read()
    lines = data.split("\n")
    text = run(lines)
    if text:
        print(text)


if __name__ == "__main__":
    main()
