from parser import ParseError, parse_id, parse_int
from store import get_body, get_environment


ORDERS = ("id", "x", "y", "speed", "energy")


def body_row(body):
    return "ROW {} {} {} {} {} {} {} {}".format(
        body.body_id, body.mass, body.x, body.y, body.vx, body.vy,
        body.speed2(), body.energy())


def query_body(tokens, environments):
    if len(tokens) != 2:
        raise ParseError("SYNTAX")
    env = get_environment(environments, parse_id(tokens[0]))
    if env is None:
        raise ParseError("NO_ENV")
    body = get_body(env, parse_id(tokens[1]))
    if body is None:
        raise ParseError("NO_BODY")
    return [body_row(body)]


def query_list(tokens, environments):
    if len(tokens) != 3:
        raise ParseError("SYNTAX")
    env = get_environment(environments, parse_id(tokens[0]))
    if env is None:
        raise ParseError("NO_ENV")
    order = tokens[1]
    if order not in ORDERS:
        raise ParseError("SYNTAX")
    limit = parse_int(tokens[2], 1, 200)
    bodies = env.body_list()
    if order == "id":
        bodies.sort(key=lambda b: b.body_id)
    elif order == "x":
        bodies.sort(key=lambda b: (b.x, b.body_id))
    elif order == "y":
        bodies.sort(key=lambda b: (b.y, b.body_id))
    elif order == "speed":
        bodies.sort(key=lambda b: (-b.speed2(), b.body_id))
    else:
        bodies.sort(key=lambda b: (-b.energy(), b.body_id))
    rows = [body_row(body) for body in bodies[:limit]]
    return rows + ["END " + str(len(rows))]


def query_range(tokens, environments):
    if len(tokens) != 3:
        raise ParseError("SYNTAX")
    env = get_environment(environments, parse_id(tokens[0]))
    if env is None:
        raise ParseError("NO_ENV")
    low = parse_int(tokens[1], -1000000, 1000000)
    high = parse_int(tokens[2], -1000000, 1000000)
    if low > high:
        raise ParseError("RANGE")
    bodies = [b for b in env.body_list() if low <= b.x <= high]
    bodies.sort(key=lambda b: (b.x, b.body_id))
    rows = [body_row(body) for body in bodies]
    return rows + ["END " + str(len(rows))]


def handle_query(tokens, environments, mode):
    if mode == "BODY":
        return query_body(tokens, environments)
    if mode == "LIST":
        return query_list(tokens, environments)
    if mode == "RANGE":
        return query_range(tokens, environments)
    raise ParseError("UNKNOWN")
