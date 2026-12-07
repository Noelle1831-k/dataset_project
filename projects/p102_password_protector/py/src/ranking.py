"""Deterministic strength ranking with explicit tie-breaking."""

from parser import parse_int


def rank_key(item):
    primary = -item.score
    secondary = item.id
    return (primary, secondary)


def ranked_entries(vault, limit):
    ordered = sorted(vault.all_entries(), key=rank_key)
    return ordered[:limit]


def rank_row(position, entry):
    return f"RANKED {position} {entry.id} {entry.service} {entry.score}"


def rank_report(vault, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    limit = parse_int(tokens[1], 1, 1000000)
    if limit is None:
        return ["ERR ARG"]
    selected = ranked_entries(vault, limit)
    lines = [f"RANK {len(selected)}"]
    for position, entry in enumerate(selected, start=1):
        lines.append(rank_row(position, entry))
    return lines
