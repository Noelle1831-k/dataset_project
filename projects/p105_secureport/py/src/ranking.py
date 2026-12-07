"""Deterministic threat ranking with multi-key tie-breaking."""

import parser
import store

MAX_TOP = 64


def rank_key(item):
    return (-item["score"], -item["denied"], item["port"], item["id"])


def ranked(registry):
    items = list(store.all_ports(registry))
    items.sort(key=rank_key)
    return items


def format_rank(position, item):
    return (
        f"{position} {item['id']} {item['port']} {item['proto']} "
        f"{item['action']} {item['score']} {item['denied']}"
    )


def top_ports(registry, args):
    if len(args) != 1:
        return ["ERR ARG"]
    limit = parser.parse_int(args[0])
    if limit is None:
        return ["ERR INT"]
    if limit < 0 or limit > MAX_TOP:
        return ["ERR RANGE"]
    picked = ranked(registry)[:limit]
    rows = [f"TOP {len(picked)}"]
    for index in range(len(picked)):
        rows.append(format_rank(index + 1, picked[index]))
    return rows
