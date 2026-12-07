"""Deterministic multi-key threat ranking with stable tie-breaks."""

from parser import err, in_range, parse_int
from store import alive_enemies, threat


def order_key(enemy):
    return (-threat(enemy), -enemy["bounty"], enemy["id"])


def handle_rank(game, tokens):
    if len(tokens) != 2:
        return [err("ARGS")]
    k = parse_int(tokens[1])
    if not in_range(k, 1, 50):
        return [err("RANGE")]
    rows = sorted(alive_enemies(game), key=order_key)
    shown = len(rows)
    if k < shown:
        shown = k
    lines = [f"OK RANK {shown}"]
    position = 0
    while position < shown:
        enemy = rows[position]
        lines.append(f"{position + 1} {enemy['id']} {threat(enemy)}")
        position += 1
    return lines
