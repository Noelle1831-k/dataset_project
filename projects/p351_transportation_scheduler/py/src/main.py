import sys

from analytics import stats
from history import History
from mutations import add_route, delete_route, update_route
from parser import parse_int, tokenize, valid_mode, valid_name
from query import render, select
from ranking import option_line, top
from store import Store


def handle_add(store, history, parts):
    if len(parts) != 9:
        return ["ERR SYNTAX"]
    route_id = parts[1]
    origin = parts[2]
    destination = parts[3]
    mode = parts[4]
    if not valid_name(route_id):
        return ["ERR BAD_ID"]
    if not valid_name(origin) or not valid_name(destination):
        return ["ERR BAD_NAME"]
    if not valid_mode(mode):
        return ["ERR BAD_MODE"]
    checks = []
    checks.append(parse_int(parts[5], 1, 10000))
    checks.append(parse_int(parts[6], 1, 10000))
    checks.append(parse_int(parts[7], 0, 1000000))
    checks.append(parse_int(parts[8], 0, 100))
    values = []
    for ok, value in checks:
        if not ok:
            return ["ERR BAD_INT"]
        values.append(value)
    route = {
        "id": route_id,
        "origin": origin,
        "destination": destination,
        "mode": mode,
        "distance": values[0],
        "duration": values[1],
        "cost": values[2],
        "traffic": values[3],
    }
    result = add_route(store, history, route)
    if result == "OK":
        return ["OK ADD " + route_id]
    return [result]


def handle_update(store, history, parts):
    if len(parts) != 5:
        return ["ERR SYNTAX"]
    parsed = []
    for token, low, high in ((parts[2], 1, 10000), (parts[3], 0, 1000000), (parts[4], 0, 100)):
        ok, value = parse_int(token, low, high)
        if not ok:
            return ["ERR BAD_INT"]
        parsed.append(value)
    result = update_route(store, history, parts[1], parsed[0], parsed[1], parsed[2])
    if result == "OK":
        return ["OK UPDATE " + parts[1]]
    return [result]


def handle_del(store, history, parts):
    if len(parts) != 2:
        return ["ERR SYNTAX"]
    result = delete_route(store, history, parts[1])
    if result == "OK":
        return ["OK DEL " + parts[1]]
    return [result]


def handle_query(store, parts):
    if len(parts) != 4:
        return ["ERR SYNTAX"]
    ok, max_cost = parse_int(parts[3], 0, 2000000000)
    if not ok:
        return ["ERR BAD_INT"]
    found = select(store, parts[1], parts[2], max_cost)
    lines = ["ROUTES " + str(len(found))]
    for route in found:
        lines.append(render(route))
    return lines


def handle_schedule(store, parts):
    if len(parts) != 5:
        return ["ERR SYNTAX"]
    ok_cost, max_cost = parse_int(parts[3], 0, 2000000000)
    ok_k, limit = parse_int(parts[4], 1, 20)
    if not ok_cost or not ok_k:
        return ["ERR BAD_INT"]
    chosen = top(store, parts[1], parts[2], max_cost, limit)
    lines = ["SCHEDULE " + str(len(chosen))]
    rank = 1
    for route in chosen:
        lines.append(option_line(rank, route))
        rank += 1
    return lines


def process(store, history, line):
    parts = tokenize(line)
    if len(parts) == 0:
        return []
    command = parts[0]
    if command == "ADD":
        return handle_add(store, history, parts)
    if command == "UPDATE":
        return handle_update(store, history, parts)
    if command == "DEL":
        return handle_del(store, history, parts)
    if command == "QUERY":
        return handle_query(store, parts)
    if command == "SCHEDULE":
        return handle_schedule(store, parts)
    if command == "UNDO":
        if len(parts) != 1:
            return ["ERR SYNTAX"]
        return [history.undo(store)]
    if command == "STATS":
        if len(parts) != 2:
            return ["ERR SYNTAX"]
        scope = parts[1]
        if scope != "ALL" and not valid_mode(scope):
            return ["ERR BAD_MODE"]
        return stats(store, scope)
    return ["ERR UNKNOWN_CMD"]


def main():
    store = Store()
    history = History()
    for line in sys.stdin:
        parts = tokenize(line)
        if len(parts) == 0:
            continue
        if parts[0] == "QUIT":
            break
        for out in process(store, history, line):
            print(out)


if __name__ == "__main__":
    main()
