"""Command router and stdin -> stdout execution loop for the maze engine."""

import sys

import parser
import store
import mutations
import history
import ranking
import analytics


def cmd_undo(state, hist, args):
    count = 1
    if len(args) > 1:
        return ["ERR SYNTAX"]
    if len(args) == 1:
        value = parser.int_arg(args, 0)
        if value is None:
            return ["ERR INT"]
        if value < 1 or value > parser.MAX_HISTORY:
            return ["ERR RANGE"]
        count = value
    applied = history.rollback(hist, state, count)
    if applied == 0:
        return ["ERR NOTHING_TO_UNDO"]
    return ["UNDO %d left=%d" % (applied, len(hist))]


def dispatch(state, hist, name, args):
    if name == "INIT":
        return mutations.cmd_init(state, hist, args)
    if name == "SPAWN":
        return mutations.cmd_spawn(state, hist, args)
    if name == "MOVE":
        return mutations.cmd_move(state, hist, args)
    if name == "FIGHT":
        return mutations.cmd_fight(state, hist, args)
    if name == "USE":
        return mutations.cmd_use(state, hist, args)
    if name == "UNDO":
        return cmd_undo(state, hist, args)
    if name == "RANK":
        return ranking.cmd_rank(state, hist, args)
    if name == "STATS":
        return analytics.cmd_stats(state, hist, args)
    return ["ERR UNKNOWN_CMD"]


def run(lines):
    state = store.new_state()
    hist = []
    output = []
    for raw in lines:
        tokens = parser.split_tokens(raw)
        if not tokens:
            continue
        parsed = parser.parse_command(tokens)
        if parsed is None:
            continue
        name, args = parsed
        if name == "QUIT":
            break
        if name != "INIT" and not state.inited:
            output.append("ERR NOT_INIT")
            continue
        output.extend(dispatch(state, hist, name, args))
    return output


def main():
    data = sys.stdin.read()
    result = run(data.splitlines())
    for line in result:
        print(line)


if __name__ == "__main__":
    main()
