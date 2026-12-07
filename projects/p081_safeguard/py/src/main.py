"""SafeGuard stdin-to-stdout command router."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def execute(state, hist, tokens):
    command = tokens[0]
    if command == "DEVICE":
        if len(tokens) != 3:
            return "ERR SYNTAX"
        device_id = tokens[1]
        trust = parser.parse_ranged(tokens[2], 0, 1000)
        if not parser.is_id(device_id) or trust is None:
            return "ERR ARG"
        saved = store.snapshot(state)
        outcome = mutations.create_device(state, device_id, trust)
        if outcome[0]:
            hist.push(saved)
        return outcome[1]
    if command == "SCAN":
        if len(tokens) != 4:
            return "ERR SYNTAX"
        device_id = tokens[1]
        severity = parser.parse_ranged(tokens[2], 1, 100)
        duration = parser.parse_ranged(tokens[3], 0, 10000)
        if not parser.is_id(device_id) or severity is None or duration is None:
            return "ERR ARG"
        saved = store.snapshot(state)
        outcome = mutations.scan_device(state, device_id, severity, duration)
        if outcome[0]:
            hist.push(saved)
        return outcome[1]
    if command == "PATCH":
        if len(tokens) != 3:
            return "ERR SYNTAX"
        device_id = tokens[1]
        delta = parser.parse_ranged(tokens[2], -500, 500, True)
        if not parser.is_id(device_id) or delta is None:
            return "ERR ARG"
        saved = store.snapshot(state)
        outcome = mutations.patch_trust(state, device_id, delta)
        if outcome[0]:
            hist.push(saved)
        return outcome[1]
    if command == "LIST":
        if len(tokens) != 2:
            return "ERR SYNTAX"
        minimum = parser.parse_ranged(tokens[1], 0, 1000)
        if minimum is None:
            return "ERR ARG"
        chosen = ranking.sort_devices(query.at_risk(state, minimum))
        for device in chosen:
            print(store.format_device(device))
        print("END %d" % len(chosen))
        return None
    if command == "TOP":
        if len(tokens) != 2:
            return "ERR SYNTAX"
        limit = parser.parse_ranged(tokens[1], 1, 256)
        if limit is None:
            return "ERR ARG"
        chosen = ranking.top_devices(query.all_devices(state), limit)
        for device in chosen:
            print(store.format_device(device))
        print("END %d" % len(chosen))
        return None
    if command == "STATS":
        if len(tokens) != 1:
            return "ERR SYNTAX"
        return analytics.stats_line(state)
    if command == "UNDO":
        if len(tokens) != 1:
            return "ERR SYNTAX"
        if not hist.has_undo():
            return "ERR NO_UNDO"
        remaining = hist.undo(state)
        return "OK UNDO %d" % remaining
    if command == "QUIT":
        if len(tokens) != 1:
            return "ERR SYNTAX"
        return "QUIT"
    return "ERR UNKNOWN"


def run():
    state = store.new_state()
    hist = history.History()
    for raw_line in sys.stdin:
        tokens = parser.tokenize(raw_line)
        if not tokens:
            continue
        line = execute(state, hist, tokens)
        if line == "QUIT":
            break
        if line is not None:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(run())
