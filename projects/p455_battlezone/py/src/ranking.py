"""Deterministic multi-key tank ranking with team/class filters."""

from parser import EngineError, expect_args, parse_int
import query
import store

TEAM_CHOICES = ("ALL", "A", "B")
TYPE_CHOICES = ("ALL", "LT", "MT", "HT")


def rank_key(tank):
    """Descending combat merit, then ascending identifier."""
    return (-tank["kills"], -tank["damage"], -tank["hp"], tank["id"])


def parse_filter(token, choices, code):
    value = token.upper()
    if value not in choices:
        raise EngineError(code)
    return value


def rank_tanks(state, args):
    """Produce at most n ranked rows followed by a count terminator."""
    if len(args) < 1 or len(args) > 3:
        raise EngineError("SYNTAX")
    store.require_ready(state)
    limit = parse_int(args[0], 0, 200)
    team = "ALL"
    kind = "ALL"
    if len(args) >= 2:
        team = parse_filter(args[1], TEAM_CHOICES, "TEAM")
    if len(args) == 3:
        kind = parse_filter(args[2], TYPE_CHOICES, "TYPE")
    candidates = query.select_tanks(state, team, kind)
    ordered = sorted(candidates, key=rank_key)
    shown = ordered[:limit]
    lines = []
    position = 1
    for tank in shown:
        lines.append("RANK {} {} {} {} {} {} {}".format(
            position, tank["id"], tank["team"], tank["type"],
            tank["kills"], tank["damage"], tank["hp"]))
        position += 1
    lines.append("END RANK {}".format(len(shown)))
    return "\n".join(lines)
