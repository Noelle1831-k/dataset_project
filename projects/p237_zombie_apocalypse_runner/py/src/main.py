"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import query
import ranking
from parser import ParseError, parse_command, tokenize
from store import World

MUTATING = ("INIT", "MOVE", "ACT", "STEP", "EXTRACT")


def dispatch(world, tokens):
    """Route one token list, guarding every mutation with a snapshot."""
    verb = parse_command(tokens)
    if verb in MUTATING:
        history.push(world)
        try:
            if verb == "INIT":
                return mutations.cmd_init(world, tokens)
            if verb == "MOVE":
                return mutations.cmd_move(world, tokens)
            if verb == "ACT":
                return mutations.cmd_act(world, tokens)
            if verb == "STEP":
                return mutations.cmd_step(world, tokens)
            return mutations.cmd_extract(world, tokens)
        except ParseError:
            history.discard(world)
            raise
    if verb == "UNDO":
        return history.cmd_undo(world, tokens)
    if verb == "STATE":
        return query.cmd_state(world, tokens)
    if verb == "QUERY":
        return query.cmd_query(world, tokens)
    if verb == "RANK":
        return ranking.cmd_rank(world, tokens)
    if verb == "STATS":
        return analytics.cmd_stats(world, tokens)
    raise ParseError("CMD")


def run(stream):
    """Consume all input lines and emit one response per command."""
    world = World()
    out = []
    for raw in stream:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        try:
            out.append(dispatch(world, tokens))
        except ParseError as err:
            out.append("ERR " + err.code)
    return "\n".join(out)


def main(argv=None):
    """Entry point reading the whole stdin buffer deterministically."""
    text = sys.stdin.read()
    result = run(text.splitlines())
    if result:
        sys.stdout.write(result + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
