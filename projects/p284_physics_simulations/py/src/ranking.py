from parser import ParseError, parse_id, parse_int
from store import get_environment


METRICS = ("energy", "mass", "speed")


def metric_value(body, metric):
    if metric == "energy":
        return body.energy()
    if metric == "mass":
        return body.mass
    return body.speed2()


def handle_rank(tokens, environments):
    if len(tokens) != 3:
        raise ParseError("SYNTAX")
    env = get_environment(environments, parse_id(tokens[0]))
    if env is None:
        raise ParseError("NO_ENV")
    metric = tokens[1]
    if metric not in METRICS:
        raise ParseError("SYNTAX")
    limit = parse_int(tokens[2], 1, 200)
    bodies = env.body_list()
    bodies.sort(key=lambda b: (-metric_value(b, metric), b.body_id))
    lines = []
    for index, body in enumerate(bodies[:limit], 1):
        score = metric_value(body, metric)
        lines.append("RANK {} {} {}".format(index, body.body_id, score))
    lines.append("END " + str(len(lines)))
    return lines
