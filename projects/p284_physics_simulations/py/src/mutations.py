from parser import ParseError, parse_env_args, parse_body_args, parse_id, parse_int
from store import Body, add_body, create_environment, get_body, get_environment, remove_body
from history import record


MAX_BODIES = 200


def handle_env_create(tokens, environments):
    env_id, width, height, gravity, friction = parse_env_args(tokens)
    if get_environment(environments, env_id) is not None:
        raise ParseError("ENV_EXISTS")
    env = create_environment(environments, env_id, width, height, gravity, friction)
    return "OK ENV_CREATE " + env.env_id


def handle_env_delete(tokens, environments):
    if len(tokens) != 1:
        raise ParseError("SYNTAX")
    env_id = parse_id(tokens[0])
    env = get_environment(environments, env_id)
    if env is None:
        raise ParseError("NO_ENV")
    count = len(env.bodies)
    del environments[env_id]
    return "OK ENV_DELETE " + env_id + " " + str(count)


def handle_env_show(tokens, environments):
    if len(tokens) != 1:
        raise ParseError("SYNTAX")
    env = get_environment(environments, parse_id(tokens[0]))
    if env is None:
        raise ParseError("NO_ENV")
    return "ENV {} {} {} {} {} {} {}".format(
        env.env_id, env.width, env.height, env.gravity, env.friction,
        len(env.bodies), env.tick)


def apply_body_args(tokens, env):
    return parse_body_args(tokens, env, 0, env.width, 0, env.height)


def handle_body_add(tokens, environments):
    if len(tokens) < 1:
        raise ParseError("SYNTAX")
    env = get_environment(environments, parse_id(tokens[0]))
    if env is None:
        raise ParseError("NO_ENV")
    if len(env.bodies) >= MAX_BODIES:
        raise ParseError("CAPACITY")
    body_id, mass, x, y, vx, vy = apply_body_args(tokens, env)
    if get_body(env, body_id) is not None:
        raise ParseError("BODY_EXISTS")
    record(env)
    add_body(env, Body(body_id, mass, x, y, vx, vy))
    return "OK BODY_ADD " + env.env_id + " " + body_id


def handle_body_set(tokens, environments):
    if len(tokens) < 1:
        raise ParseError("SYNTAX")
    env = get_environment(environments, parse_id(tokens[0]))
    if env is None:
        raise ParseError("NO_ENV")
    body_id, mass, x, y, vx, vy = apply_body_args(tokens, env)
    body = get_body(env, body_id)
    if body is None:
        raise ParseError("NO_BODY")
    record(env)
    body.mass = mass
    body.x = x
    body.y = y
    body.vx = vx
    body.vy = vy
    return "OK BODY_SET " + env.env_id + " " + body_id


def handle_body_del(tokens, environments):
    if len(tokens) != 2:
        raise ParseError("SYNTAX")
    env = get_environment(environments, parse_id(tokens[0]))
    if env is None:
        raise ParseError("NO_ENV")
    body_id = parse_id(tokens[1])
    if get_body(env, body_id) is None:
        raise ParseError("NO_BODY")
    record(env)
    remove_body(env, body_id)
    return "OK BODY_DEL " + env.env_id + " " + body_id


def friction_velocity(vx, friction):
    if vx == 0:
        return 0
    scale = 10000 - friction
    magnitude = (abs(vx) * scale) // 10000
    return magnitude if vx > 0 else -magnitude


def reflect_position(value, limit):
    if 0 <= value <= limit:
        return value, 1
    negative = value < 0
    if negative:
        value = -value
    period = 2 * limit
    quotient, remainder = divmod(value, period)
    if remainder == 0:
        position = 0
        flips = 2 * quotient - 1
    elif remainder <= limit:
        position = remainder
        flips = 2 * quotient
    else:
        position = period - remainder
        flips = 2 * quotient + 1
    if negative:
        flips += 1
    direction = -1 if flips % 2 == 1 else 1
    return position, direction


def advance_body(body, env):
    body.vy += env.gravity
    body.vx = friction_velocity(body.vx, env.friction)
    body.x += body.vx
    body.y += body.vy
    body.x, flip_x = reflect_position(body.x, env.width)
    body.y, flip_y = reflect_position(body.y, env.height)
    if flip_x < 0:
        body.vx = -body.vx
    if flip_y < 0:
        body.vy = -body.vy


def handle_step(tokens, environments):
    if len(tokens) != 2:
        raise ParseError("SYNTAX")
    env = get_environment(environments, parse_id(tokens[0]))
    if env is None:
        raise ParseError("NO_ENV")
    ticks = parse_int(tokens[1], 1, 1000)
    record(env)
    for _ in range(ticks):
        for body in env.bodies.values():
            advance_body(body, env)
        env.tick += 1
    return "OK STEP {} {}".format(env.env_id, env.tick)


def handle_body(tokens, environments, subcommand):
    if subcommand == "ADD":
        return handle_body_add(tokens, environments)
    if subcommand == "SET":
        return handle_body_set(tokens, environments)
    if subcommand == "DEL":
        return handle_body_del(tokens, environments)
    raise ParseError("UNKNOWN")
