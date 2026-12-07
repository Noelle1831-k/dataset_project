"""Filtered listings and single-entity lookups."""

from parser import parse_int, token_upper, valid_id
from store import TYPE_STATS, find_enemy


def match_filters(enemy, mode, etype, low, high):
    if mode == "ALIVE" and not enemy["alive"]:
        return False
    if mode == "DEAD" and enemy["alive"]:
        return False
    if mode == "TYPE" and enemy["etype"] != etype:
        return False
    if mode == "HP":
        if enemy["hp"] < low or enemy["hp"] > high:
            return False
    return True


def format_enemy(enemy):
    state = "ALIVE"
    if not enemy["alive"]:
        state = "DEAD"
    return "E %s %s %d/%d %d %s" % (
        enemy["id"], enemy["etype"], enemy["hp"], enemy["max_hp"],
        enemy["threat"], state)


def cmd_list(state, args):
    mode = "ALL"
    etype = ""
    low = 0
    high = 0
    if len(args) == 0:
        mode = "ALL"
    elif len(args) == 1 and token_upper(args[0]) in ("ALIVE", "DEAD"):
        mode = token_upper(args[0])
    elif len(args) == 2 and token_upper(args[0]) == "TYPE":
        etype = token_upper(args[1])
        if etype not in TYPE_STATS:
            return "ERR ARG_TYPE"
        mode = "TYPE"
    elif len(args) == 3 and token_upper(args[0]) == "HP":
        ok_low, low = parse_int(args[1])
        if not ok_low:
            return "ERR ARG_TYPE"
        ok_high, high = parse_int(args[2])
        if not ok_high:
            return "ERR ARG_TYPE"
        if low < 0 or high > 9999 or low > high:
            return "ERR ARG_RANGE"
        mode = "HP"
    else:
        return "ERR ARG_COUNT"
    rows = []
    for enemy in state["enemies"]:
        if match_filters(enemy, mode, etype, low, high):
            rows.append(format_enemy(enemy))
    lines = ["OK LIST count=%d" % len(rows)]
    for row in rows:
        lines.append(row)
    return "\n".join(lines)


def cmd_query(state, args):
    if len(args) != 1:
        return "ERR ARG_COUNT"
    if not valid_id(args[0]):
        return "ERR BAD_ID"
    enemy = find_enemy(state, args[0])
    if enemy is None:
        return "ERR NO_TARGET"
    label = "ALIVE"
    if not enemy["alive"]:
        label = "DEAD"
    return ("OK QUERY id=%s type=%s hp=%d max=%d threat=%d state=%s spawned=%d"
            % (enemy["id"], enemy["etype"], enemy["hp"], enemy["max_hp"],
               enemy["threat"], label, enemy["spawned"]))
