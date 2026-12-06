"""Deterministic score ranking with explicit identifier tie-breaking."""

import parser


def rank(store, tokens):
    if len(tokens) != 2:
        print("ERR SYNTAX")
        return
    limit = parser.parse_int(tokens[1])
    if limit is None or limit < 1 or limit > 1000000:
        print("ERR ARG")
        return
    scored = []
    for item in store.items:
        score = parser.territory_score(item.power, item.loyalty, item.terrain)
        scored.append((score, item.tid))
    scored.sort(key=lambda pair: (-pair[0], pair[1]))
    actual = min(limit, len(scored))
    print("OK RANK", actual)
    for index in range(actual):
        score, tid = scored[index]
        print("R", index + 1, tid, score)
