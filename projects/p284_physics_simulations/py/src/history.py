from parser import ParseError, parse_id, parse_int
from store import get_environment, restore_environment, snapshot_environment


MAX_HISTORY = 2000


def record(env):
    env.history.append(snapshot_environment(env))
    if len(env.history) > MAX_HISTORY:
        del env.history[0]


def undo(env, count):
    if count > len(env.history):
        raise ParseError("HISTORY")
    for _ in range(count):
        snapshot = env.history.pop()
        restore_environment(env, snapshot)


def handle_undo(tokens, environments):
    if len(tokens) != 2:
        raise ParseError("SYNTAX")
    env_id = parse_id(tokens[0])
    env = get_environment(environments, env_id)
    if env is None:
        raise ParseError("NO_ENV")
    count = parse_int(tokens[1], 1, 2000)
    undo(env, count)
    return "OK UNDO {} {} {}".format(env.env_id, env.tick, len(env.history))
