import sys

import history
import mutations
import parser
import query


def _error(code):
    print("ERR " + code)


def _do_init(tokens):
    if len(tokens) != 5:
        return None, "ARGS"
    values = []
    for token in tokens[1:]:
        value = parser.parse_int(token, -1000, 1000)
        if value is None:
            return None, "SYNTAX"
        values.append(value)
    if values[0] < 10 or values[0] > 1000 or values[1] < 10 or values[1] > 1000:
        return None, "DOMAIN"
    if values[2] < 0 or values[2] > 50 or values[3] < 1 or values[3] > 10:
        return None, "DOMAIN"
    return mutations.init_game(values[0], values[1], values[2], values[3]), None


def _do_spawn(state, tokens):
    if len(tokens) != 7:
        return "ARGS"
    kind = parser.parse_kind(tokens[1])
    entity_id = parser.parse_id(tokens[2])
    x_value = parser.parse_coord(tokens[3])
    y_value = parser.parse_coord(tokens[4])
    hp = parser.parse_int(tokens[5], 1, 100)
    threat = parser.parse_int(tokens[6], 0, 20)
    if kind is None or entity_id is None or x_value is None or y_value is None:
        return "SYNTAX"
    if hp is None or threat is None:
        return "SYNTAX"
    code = mutations.spawn(state, kind, entity_id, x_value, y_value, hp, threat)
    if code is not None:
        return code
    print("OK SPAWN " + entity_id + " kind=" + kind + " count=" + str(len(state["entities"])))
    return None


def _do_fire(state, tokens):
    if len(tokens) != 3:
        return "ARGS"
    entity_id = parser.parse_id(tokens[1])
    power = parser.parse_int(tokens[2], 1, 5)
    if entity_id is None or power is None:
        return "SYNTAX"
    result = mutations.fire(state, entity_id, power)
    if "err" in result:
        return result["err"]
    print(
        "FIRE " + result["id"] +
        " damage=" + str(result["damage"]) +
        " hp=" + str(result["hp"]) +
        " killed=" + ("1" if result["killed"] else "0") +
        " energy=" + str(state["ship"]["energy"]) +
        " score=" + str(state["score"]) +
        " tick=" + str(state["tick"])
    )
    return None


def _do_move(state, tokens):
    if len(tokens) != 3:
        return "ARGS"
    dx = parser.parse_step(tokens[1])
    dy = parser.parse_step(tokens[2])
    if dx is None or dy is None:
        return "SYNTAX"
    if dx == 0 and dy == 0:
        return "ARGS"
    result = mutations.move(state, dx, dy)
    if "err" in result:
        return result["err"]
    collected = result["collected"] if result["collected"] is not None else "none"
    print(
        "MOVE x=" + str(result["x"]) + " y=" + str(result["y"]) +
        " hull=" + str(state["ship"]["hull"]) +
        " shield=" + str(state["ship"]["shield"]) +
        " energy=" + str(state["ship"]["energy"]) +
        " tick=" + str(state["tick"]) +
        " collect=" + collected
    )
    return None


def _do_shield(state, tokens):
    if len(tokens) != 2:
        return "ARGS"
    amount = parser.parse_int(tokens[1], 1, 20)
    if amount is None:
        return "SYNTAX"
    code = mutations.raise_shield(state, amount)
    if code is not None:
        return code
    print(
        "SHIELD shield=" + str(state["ship"]["shield"]) +
        " energy=" + str(state["ship"]["energy"]) +
        " hull=" + str(state["ship"]["hull"]) +
        " tick=" + str(state["tick"])
    )
    return None


def _do_undo(state, tokens):
    if len(tokens) != 2:
        return "ARGS"
    amount = parser.parse_int(tokens[1], 1, 64)
    if amount is None:
        return "SYNTAX"
    code = history.undo(state, amount)
    if code is not None:
        return code
    print("UNDO n=" + str(amount) + " tick=" + str(state["tick"]))
    return None


def _do_query(state, tokens):
    if len(tokens) < 2:
        return "ARGS"
    subcommand = tokens[1].upper()
    if subcommand == "STATE" and len(tokens) == 2:
        lines = query.query_state(state)
    elif subcommand == "LIST" and len(tokens) == 2:
        lines = query.query_list(state)
    elif subcommand == "RANK" and len(tokens) == 2:
        lines = query.query_rank(state)
    elif subcommand == "STATS" and len(tokens) == 2:
        lines = query.query_stats(state)
    elif subcommand == "NEAR" and len(tokens) == 5:
        x_value = parser.parse_coord(tokens[2])
        y_value = parser.parse_coord(tokens[3])
        radius = parser.parse_int(tokens[4], 0, 200)
        if x_value is None or y_value is None or radius is None:
            return "SYNTAX"
        lines = query.query_near(state, x_value, y_value, radius)
    else:
        return "QUERY"
    for line in lines:
        print(line)
    return None


def execute(state, tokens):
    command = tokens[0].upper()
    if command == "INIT":
        next_state, error = _do_init(tokens)
        if error is not None:
            _error(error)
            return state
        state = next_state
        print("OK INIT tick=0 score=0")
        return state
    if state is None:
        _error("NO_INIT")
        return state
    error = None
    if command == "SPAWN":
        error = _do_spawn(state, tokens)
    elif command == "FIRE":
        error = _do_fire(state, tokens)
    elif command == "MOVE":
        error = _do_move(state, tokens)
    elif command == "SHIELD":
        error = _do_shield(state, tokens)
    elif command == "UNDO":
        error = _do_undo(state, tokens)
    elif command == "QUERY":
        error = _do_query(state, tokens)
    else:
        error = "UNKNOWN"
    if error is not None:
        _error(error)
    return state


def main():
    state = None
    for raw in sys.stdin:
        tokens = parser.tokenize(raw)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        try:
            state = execute(state, tokens)
        except Exception:
            _error("INTERNAL")


if __name__ == "__main__":
    main()
