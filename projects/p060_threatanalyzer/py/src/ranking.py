"""Deterministic multi-key risk ranking with explicit tie-breakers."""

import parser


def rank_key(record):
    """Severity first, confidence second, and lexical ID last."""
    return (-record["severity"], -record["confidence"], record["id"])


def qualified(store, minimum_confidence):
    selected = []
    for record in store.items:
        if record["confidence"] >= minimum_confidence:
            selected.append(record)
    return selected


def rank(store, args):
    if not parser.exact_args(args, 2):
        return ["ERR ARGS"]
    k_text, confidence_text = args
    k = parser.parse_int(k_text, 1, 1000)
    if k is None:
        return ["ERR K_RANGE"]
    minimum_confidence = parser.parse_int(confidence_text, 0, 10000)
    if minimum_confidence is None:
        return ["ERR CONF_RANGE"]
    selected = qualified(store, minimum_confidence)
    selected.sort(key=rank_key)
    shown = selected[:k]
    lines = ["RANK " + str(len(shown))]
    for record in shown:
        lines.append(" ".join([
            record["id"], str(record["severity"]),
            str(record["confidence"]), record["source"]]))
    return lines


def best(store):
    """Return the current highest-ranked live threat, if any."""
    selected = qualified(store, 0)
    if not selected:
        return None
    selected.sort(key=rank_key)
    return selected[0]
