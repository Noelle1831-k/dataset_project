"""stdin -> stdout command dispatcher for the war command engine."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import history
import mutations
import parser
import ranking
import store


def new_game():
    """Fresh session: pre-INIT state and an empty undo stack."""
    return {"state": store.empty_state(), "undo": []}


def handle(game, tokens):
    """Route exactly one tokenized command and return its output lines."""
    command = tokens[0]
    count = len(tokens)
    if command == "INIT":
        if count != 3:
            return [parser.error("BAD_SYNTAX")]
        gold = parser.parse_nonneg(tokens[1])
        cap = parser.parse_nonneg(tokens[2])
        if gold is None or cap is None:
            return [parser.error("BAD_INT")]
        return mutations.init(game, gold, cap)
    if command == "RECRUIT":
        if count != 4:
            return [parser.error("BAD_SYNTAX")]
        return mutations.recruit(game, tokens[1], tokens[2], tokens[3])
    if command == "DEPLOY":
        if count != 3:
            return [parser.error("BAD_SYNTAX")]
        return mutations.deploy(game, tokens[1], tokens[2])
    if command == "ATTACK":
        if count != 3:
            return [parser.error("BAD_SYNTAX")]
        return mutations.attack(game, tokens[1], tokens[2])
    if command == "DISBAND":
        if count != 2:
            return [parser.error("BAD_SYNTAX")]
        return mutations.disband(game, tokens[1])
    if command == "UNDO":
        if count != 1:
            return [parser.error("BAD_SYNTAX")]
        return history.undo(game)
    if command == "RANK":
        if count != 2 and count != 3:
            return [parser.error("BAD_SYNTAX")]
        limit = parser.parse_nonneg(tokens[1])
        if limit is None:
            return [parser.error("BAD_INT")]
        if limit == 0:
            return [parser.error("BAD_K")]
        terr_name = tokens[2] if count == 3 else None
        return ranking.rank(game["state"], limit, terr_name)
    if command == "STATS":
        if count != 1:
            return [parser.error("BAD_SYNTAX")]
        return analytics.stats(game["state"])
    return [parser.error("UNKNOWN_CMD")]


def run(text):
    """Consume a full transcript and collect every emitted line."""
    game = new_game()
    output = []
    for raw in text.split("\n"):
        tokens = parser.tokenize(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) > 1:
                output.append(parser.error("BAD_SYNTAX"))
                continue
            break
        output.extend(handle(game, tokens))
    return output


def main():
    """Read all stdin, execute the transcript, print buffered output."""
    lines = run(sys.stdin.read())
    for line in lines:
        print(line)


if __name__ == "__main__":
    main()
