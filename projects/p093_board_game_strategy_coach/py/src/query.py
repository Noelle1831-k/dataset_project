"""Predicate matching and ordered range scans over the player table."""

from parser import parse_int, arity
from store import FIELDS, score_of

FIELD_NAMES = FIELDS + ("score",)
OPS = ("<", "<=", ">", ">=", "==", "!=")


def numeric_key(player):
    """Numeric suffix ordering so P2 precedes P10."""
    return int(player.pid[1:])


def compare(left, op, right):
    """Explicit integer comparison table; no string coercion anywhere."""
    if op == "<":
        return left < right
    if op == "<=":
        return left <= right
    if op == ">":
        return left > right
    if op == ">=":
        return left >= right
    if op == "==":
        return left == right
    if op == "!=":
        return left != right
    return False


def select(game, field, op, value):
    """Scan every player once and collect matching (pid, value) pairs."""
    picked = []
    for player in game.players:
        left = player.get_field(field)
        if left is None:
            continue
        if compare(left, op, value):
            picked.append((numeric_key(player), player.pid, left))
    picked.sort()
    return [(pid, hit) for _, pid, hit in picked]


def cmd_query(game, tokens):
    """QUERY <field> <op> <value> — filter and list matching players."""
    if not game.ready:
        return ["ERR NO_INIT"]
    if not arity(tokens, 4):
        return ["ERR ARGS"]
    field = tokens[1].lower()
    op = tokens[2]
    value = parse_int(tokens[3], 0, 10000)
    if field not in FIELD_NAMES:
        return ["ERR BAD_FIELD"]
    if op not in OPS:
        return ["ERR BAD_OP"]
    if value is None:
        return ["ERR RANGE"]
    hits = select(game, field, op, value)
    lines = ["QUERY " + str(len(hits))]
    for pid, hit in hits:
        lines.append("Q %s %d" % (pid, hit))
    return lines


def top_by_score(game, limit):
    """Highest scoring players as an ascending-position ranking."""
    ordered = sorted(game.players, key=lambda p: (-score_of(p), -p.vp, p.pid))
    return ordered[:limit]
