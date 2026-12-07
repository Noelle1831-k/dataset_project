"""stdin/stdout command router for the challenge creator."""

import sys

from analytics import stats_lines
from history import undo_last
from mutations import add_mission, add_play, create_challenge, set_limit
from parser import ParseError, parse_id, parse_int, tokenize
from query import answer
from ranking import rank_lines
from store import find_challenge, make_state

EXIT = object()


def require_challenge(state, cid):
    challenge = find_challenge(state, cid)
    if challenge is None:
        raise ParseError("UNKNOWN_ID")
    return challenge


def dispatch(state, tokens):
    command = tokens[0].upper()
    if command == "QUIT":
        if len(tokens) != 1:
            raise ParseError("BAD_ARGS")
        return EXIT
    if command == "CREATE":
        return create_challenge(state, tokens)
    if command == "MISSION":
        return add_mission(state, tokens)
    if command == "LIMIT":
        return set_limit(state, tokens)
    if command == "PLAY":
        return add_play(state, tokens)
    if command == "UNDO":
        if len(tokens) != 2:
            raise ParseError("BAD_ARGS")
        cid = parse_id(tokens[1])
        kind = undo_last(state, cid)
        return ["OK UNDO %s %s" % (cid, kind)]
    if command == "QUERY":
        if len(tokens) != 3:
            raise ParseError("BAD_ARGS")
        cid = parse_id(tokens[1])
        challenge = require_challenge(state, cid)
        return answer(challenge, tokens[2].upper())
    if command == "RANK":
        if len(tokens) != 3:
            raise ParseError("BAD_ARGS")
        cid = parse_id(tokens[1])
        challenge = require_challenge(state, cid)
        limit = parse_int(tokens[2], 1, 1000000)
        return rank_lines(challenge, limit)
    if command == "STATS":
        if len(tokens) != 2:
            raise ParseError("BAD_ARGS")
        cid = parse_id(tokens[1])
        challenge = require_challenge(state, cid)
        return stats_lines(challenge)
    raise ParseError("UNKNOWN_COMMAND")


def run():
    state = make_state()
    for line in sys.stdin:
        tokens = tokenize(line)
        if len(tokens) == 0:
            continue
        try:
            result = dispatch(state, tokens)
            if result is EXIT:
                break
            for output in result:
                print(output)
        except ParseError as error:
            print("ERR %s" % error.code)
        except ValueError:
            print("ERR BAD_ARGS")


if __name__ == "__main__":
    run()
