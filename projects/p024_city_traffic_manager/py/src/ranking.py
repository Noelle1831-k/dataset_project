"""Deterministic multi-key ranking of congested roads."""

import parser
import query


def cmd_rank(city, tokens):
    if len(tokens) < 2 or len(tokens) > 3:
        return ["ERR ARG"]
    limit = parser.parse_int(tokens[1])
    if limit is None:
        return ["ERR ARG"]
    if limit < 1 or limit > 1000:
        return ["ERR RANGE"]
    node = None
    if len(tokens) == 3:
        node = tokens[2]
        if not parser.is_name(node):
            return ["ERR ARG"]
    pool = query.matching(city, node, 0)
    pool.sort(key=lambda road: (-road["queue"], road["id"]))
    shown = min(limit, len(pool))
    lines = ["RANK %d" % shown]
    position = 1
    while position <= shown:
        road = pool[position - 1]
        lines.append("%d %s %d %d %d" % (position, road["id"], road["queue"],
                                        road["flow"], query.congestion_bp(road)))
        position += 1
    return lines
