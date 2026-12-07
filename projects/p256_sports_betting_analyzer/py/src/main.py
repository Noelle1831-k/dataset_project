import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def handle_predict(state, tokens):
    if not state.initialized:
        return "ERR STATE"
    if len(tokens) != 2 or not parser.valid_id(tokens[1]):
        return "ERR ARG"
    match = query.find_match(state, tokens[1])
    if match is None:
        return "ERR NOTFOUND"
    probabilities = ranking.prediction(match)
    candidates = ranking.build_candidates(probabilities, match)
    best = ranking.best_candidate(candidates)
    return "PREDICT {} {} {} {} {} {} {}".format(
        match.mid,
        probabilities[0],
        probabilities[1],
        probabilities[2],
        best["out"],
        best["odds"],
        best["ev"],
    )


def execute(state, hist, tokens):
    command = tokens[0].upper()
    if command == "INIT":
        action, apply = "INIT", mutations.apply_init
    elif command == "MATCH":
        action, apply = "MATCH", mutations.apply_match
    elif command == "BET":
        action, apply = "BET", mutations.apply_bet
    elif command == "SETTLE":
        action, apply = "SETTLE", mutations.apply_settle
    else:
        return state, None
    snapshot = store.clone_state(state)
    ok, message = apply(state, tokens)
    if ok:
        hist.push(action, snapshot)
    return state, message


def main():
    state = store.new_state()
    hist = history.History()
    for line in sys.stdin:
        tokens = parser.split_line(line)
        if not tokens:
            continue
        command = tokens[0].upper()
        if command == "QUIT":
            if len(tokens) == 1:
                break
            print("ERR SYNTAX")
            continue
        if command in ("INIT", "MATCH", "BET", "SETTLE"):
            state, message = execute(state, hist, tokens)
            print(message)
            continue
        if command == "UNDO":
            if len(tokens) != 1:
                print("ERR SYNTAX")
                continue
            entry = hist.pop()
            if entry is None:
                print("ERR NO_UNDO")
                continue
            label, state = entry
            tail = str(state.bankroll) if state.initialized else "UNINIT"
            print(f"OK UNDO {label} {tail}")
            continue
        if command == "PREDICT":
            print(handle_predict(state, tokens))
            continue
        if command == "STATS":
            if len(tokens) != 1:
                print("ERR SYNTAX")
            elif not state.initialized:
                print("ERR STATE")
            else:
                print(analytics.summarize(state))
            continue
        print("ERR UNKNOWN")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
