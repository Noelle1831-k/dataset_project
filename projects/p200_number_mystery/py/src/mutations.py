"""State transitions: level creation, answer submission and hint requests."""

import history
from parser import GEN_RULES, OPS, parse_id, parse_int, parse_rule
from store import MAX_HINTS, MAX_LEVELS, Level


def create_level(store, toks):
    """Validate LEVEL arguments and register a freshly generated puzzle."""
    if len(toks) != 7:
        return ["ERR SYNTAX"]
    lid = parse_id(toks[1])
    gen = parse_rule(toks[2], GEN_RULES)
    op = parse_rule(toks[3], OPS)
    a = parse_int(toks[4])
    b = parse_int(toks[5])
    n = parse_int(toks[6])
    if lid is None or a is None or b is None or n is None:
        return ["ERR SYNTAX"]
    if gen is None or op is None:
        return ["ERR BAD_RULE"]
    if a < 0 or a > 1000 or b < 0 or b > 1000 or n < 1 or n > 60:
        return ["ERR RANGE"]
    if store.has(lid):
        return ["ERR DUP_ID"]
    if store.count() >= MAX_LEVELS:
        return ["ERR LIMIT"]
    level = Level(lid, gen, op, a, b, n)
    store.add(level)
    history.push(store, "LEVEL", lid, None)
    return ["LEVEL %s ready" % lid]


def answer_level(store, toks):
    """Compare the submitted value with the computed answer and score it."""
    if len(toks) != 3:
        return ["ERR SYNTAX"]
    lid = parse_id(toks[1])
    value = parse_int(toks[2])
    if lid is None or value is None:
        return ["ERR SYNTAX"]
    if value < 0:
        return ["ERR BAD_VALUE"]
    level = store.get(lid)
    if level is None:
        return ["ERR NO_LEVEL"]
    if level.solved:
        return ["ERR SOLVED"]
    snap = level.snapshot()
    if value == level.answer:
        points = 100 + 10 * level.n - 25 * level.hints - 8 * level.attempts
        if points < 1:
            points = 1
        level.solved = True
        level.score = points
        history.push(store, "ANSWER", lid, snap)
        total = store.totals()[0]
        return ["CORRECT %s %d answer=%d total=%d" % (lid, points, level.answer, total)]
    level.attempts += 1
    history.push(store, "ANSWER", lid, snap)
    return ["WRONG %s %d" % (lid, level.attempts)]


def request_hint(store, toks):
    """Buy one of three progressive hints for an unsolved level."""
    if len(toks) != 2:
        return ["ERR SYNTAX"]
    lid = parse_id(toks[1])
    if lid is None:
        return ["ERR SYNTAX"]
    level = store.get(lid)
    if level is None:
        return ["ERR NO_LEVEL"]
    if level.solved:
        return ["ERR SOLVED"]
    if level.hints >= MAX_HINTS:
        return ["ERR HINT_LIMIT"]
    snap = level.snapshot()
    level.hints += 1
    history.push(store, "HINT", lid, snap)
    if level.hints == 1:
        body = "GEN=%s OP=%s N=%d" % (level.gen, level.op, level.n)
    elif level.hints == 2:
        parity = "EVEN" if level.answer % 2 == 0 else "ODD"
        body = "PARITY=%s DIGITS=%d" % (parity, len(str(level.answer)))
    else:
        body = "MOD100=%d" % (level.answer % 100)
    return ["HINT %s %d %s" % (lid, level.hints, body)]
