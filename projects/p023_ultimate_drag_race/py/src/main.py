"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store

MUTATING = ("INIT", "CAR", "RACE", "NITRO", "STEP")

HANDLERS = {
    "INIT": mutations.do_init,
    "CAR": mutations.do_car,
    "RACE": mutations.do_race,
    "STEP": mutations.do_step,
    "NITRO": mutations.do_nitro,
    "STATE": query.do_state,
    "RANK": ranking.do_rank,
    "STATS": analytics.do_stats,
}


def handle_undo(state, args):
    if len(args) != 0:
        return ["ERR SYNTAX"]
    label = history.undo_last(state)
    if label is None:
        return ["ERR NO_UNDO"]
    return ["OK UNDO %s" % label]


def dispatch(state, tokens):
    cmd = tokens[0].upper()
    args = tokens[1:]
    if cmd == "UNDO":
        return handle_undo(state, args)
    handler = HANDLERS.get(cmd)
    if handler is None:
        return ["ERR UNKNOWN"]
    if cmd in MUTATING:
        history.push_snapshot(state, cmd)
        result = handler(state, args)
        if result and result[0].startswith("ERR"):
            history.drop_snapshot(state)
        return result
    return handler(state, args)


def run(text):
    state = store.new_state()
    out = []
    for raw in text.splitlines():
        line = raw.strip()
        if not line:
            continue
        tokens = parser.split_tokens(line)
        if tokens[0].upper() == "QUIT":
            break
        for item in dispatch(state, tokens):
            out.append(item)
    return out


def main():
    text = sys.stdin.read()
    for line in run(text):
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
