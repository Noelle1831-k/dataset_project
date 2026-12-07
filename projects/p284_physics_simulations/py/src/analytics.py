from parser import ParseError, parse_id
from store import get_environment


def collect_metrics(env):
    total_mass = 0
    total_energy = 0
    momentum_x = 0
    momentum_y = 0
    total_speed2 = 0
    count = 0
    max_x = 0
    min_y = 0
    bodies = env.body_list()
    for body in bodies:
        speed2 = body.speed2()
        total_mass += body.mass
        total_energy += body.mass * speed2
        momentum_x += body.mass * body.vx
        momentum_y += body.mass * body.vy
        total_speed2 += speed2
        if count == 0 or body.x > max_x:
            max_x = body.x
        if count == 0 or body.y < min_y:
            min_y = body.y
        count += 1
    average = total_speed2 // count if count > 0 else 0
    return (count, total_mass, total_energy, momentum_x, momentum_y,
            average, max_x, min_y)


def handle_stats(tokens, environments):
    if len(tokens) != 1:
        raise ParseError("SYNTAX")
    env = get_environment(environments, parse_id(tokens[0]))
    if env is None:
        raise ParseError("NO_ENV")
    metrics = collect_metrics(env)
    return "STATS {} {} {} {} {} {} {} {} {}".format(
        env.env_id, metrics[0], metrics[1], metrics[2], metrics[3],
        metrics[4], metrics[5], metrics[6], metrics[7]) + " " + str(env.tick)
