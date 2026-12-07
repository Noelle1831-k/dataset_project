"""Deterministic roster ordering and top-K ranking command."""

import parser


def sort_key(record):
    alive_rank = 0 if record["alive"] else 1
    return (alive_rank, -record["reward"], -record["hp"], record["id"])


def ordered(state):
    items = list(state["enemies"])
    items.sort(key=sort_key)
    return items


def keep(items, mode):
    kept = []
    for record in items:
        if mode == "all":
            kept.append(record)
        elif mode == "alive" and record["alive"]:
            kept.append(record)
        elif mode == "dead" and not record["alive"]:
            kept.append(record)
    return kept


def rank_command(state, args):
    if not state["init"]:
        return "ERR NOINIT"
    if len(args) < 1:
        return "ERR ARG"
    mode = args[0]
    limit = 0
    if mode == "top":
        if len(args) != 2:
            return "ERR ARG"
        limit = parser.parse_int(args[1])
        if limit is None or limit < 1 or limit > 12:
            return "ERR RANGE"
    else:
        if len(args) != 1:
            return "ERR ARG"
        if mode != "all" and mode != "alive" and mode != "dead":
            return "ERR MODE"
    items = ordered(state)
    if mode == "top":
        items = items[:limit]
    else:
        items = keep(items, mode)
    lines = ["RANK {0}".format(len(items))]
    position = 1
    for record in items:
        flag = 1 if record["alive"] else 0
        lines.append("{0} {1} {2} {3} {4}".format(
            position, record["id"], record["hp"], record["reward"], flag))
        position += 1
    return "\n".join(lines)
