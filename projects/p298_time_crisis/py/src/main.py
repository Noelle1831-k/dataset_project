"""Command router and stdin -> stdout execution loop."""

import sys

from parser import tokenize, token_upper
from store import new_state
from mutations import cmd_init, cmd_spawn, cmd_engage, cmd_cover, cmd_step
from mutations import cmd_despawn
from history import cmd_undo
from query import cmd_list, cmd_query
from ranking import cmd_rank
from analytics import cmd_stats

HANDLERS = {
    "INIT": cmd_init,
    "SPAWN": cmd_spawn,
    "ENGAGE": cmd_engage,
    "COVER": cmd_cover,
    "STEP": cmd_step,
    "DESPAWN": cmd_despawn,
    "UNDO": cmd_undo,
    "LIST": cmd_list,
    "QUERY": cmd_query,
    "RANK": cmd_rank,
    "STATS": cmd_stats,
}


def dispatch(state, cmd, args):
    if cmd not in HANDLERS:
        return "ERR UNKNOWN_CMD"
    if cmd != "INIT" and not state["init"]:
        return "ERR NO_INIT"
    return HANDLERS[cmd](state, args)


def run_stream(stream):
    state = new_state()
    for raw in stream:
        parts = tokenize(raw)
        if len(parts) == 0:
            continue
        cmd = token_upper(parts[0])
        if cmd == "QUIT":
            break
        result = dispatch(state, cmd, parts[1:])
        print(result)


def main():
    run_stream(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
