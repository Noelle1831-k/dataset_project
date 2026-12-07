"""Deterministic multi-key ranking of completed races."""

from parser import CliError, parse_int
import store


def rank_key(race):
    """Higher score first, then faster time, then earlier creation."""
    return (-race["score"], race["time"], race["seq"])


def ranked(engine):
    """Full race archive in leaderboard order."""
    return sorted(engine["races"], key=rank_key)


def top_command(engine, tokens):
    """TOP <k> -> header plus ranked rows carrying their position."""
    if len(tokens) < 2:
        raise CliError("NO_ARGS")
    if len(tokens) > 2:
        raise CliError("EXTRA_ARGS")
    k = parse_int(tokens[1], 1, 50, "BAD_ARG")
    rows = ranked(engine)
    limit = k
    if limit > len(rows):
        limit = len(rows)
    lines = ["TOP " + str(limit)]
    for i in range(limit):
        race = rows[i]
        lines.append(
            str(i + 1)
            + " "
            + race["id"]
            + " "
            + race["car"]
            + " "
            + race["track"]
            + " "
            + str(race["time"])
            + " "
            + str(race["score"])
        )
    return lines
