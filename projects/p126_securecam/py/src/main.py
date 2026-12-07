"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


ROUTES = {
    "CAM_ADD": mutations.do_add,
    "CAM_UPDATE": mutations.do_update,
    "CAM_DEL": mutations.do_del,
    "EVENT": mutations.do_event,
    "QUERY": query.do_query,
    "RANK": ranking.do_rank,
    "STATS": analytics.do_stats,
    "UNDO": history.do_undo,
}


def dispatch(state, tokens):
    """Execute one tokenized command and return the lines to print."""
    name = tokens[0]
    handler = ROUTES.get(name)
    if handler is None:
        return ["ERR UNKNOWN_CMD"]
    return handler(state, tokens)


def run(text, out):
    """Consume the whole script; QUIT ends early with a normal status."""
    state = store.State()
    for line in text.splitlines():
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) != 1:
                out.append("ERR ARG_COUNT")
                continue
            break
        for result in dispatch(state, tokens):
            out.append(result)
    return 0


def main():
    out = []
    code = run(sys.stdin.read(), out)
    for line in out:
        print(line)
    return code


if __name__ == "__main__":
    sys.exit(main())
