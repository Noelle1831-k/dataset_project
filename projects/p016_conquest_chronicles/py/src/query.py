"""Filtered territory scans and stable identifier ordering."""

import parser


def query(store, tokens):
    if len(tokens) != 3:
        print("ERR SYNTAX")
        return
    terrain = parser.terrain_id(tokens[1])
    minimum = parser.parse_nonneg(tokens[2])
    if terrain < 0:
        print("ERR TERRAIN")
        return
    if minimum is None:
        print("ERR ARG")
        return
    matches = []
    for item in store.items:
        if terrain != 5 and item.terrain != terrain:
            continue
        if item.power < minimum:
            continue
        matches.append(item)
    matches.sort(key=lambda item: item.tid)
    print("OK QUERY", len(matches))
    for item in matches:
        score = parser.territory_score(item.power, item.loyalty, item.terrain)
        print("T", item.tid, item.name, parser.terrain_name(item.terrain),
              item.power, item.loyalty, score)
