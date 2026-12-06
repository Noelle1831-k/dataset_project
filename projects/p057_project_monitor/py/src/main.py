"""Protocol dispatcher and stdin execution loop for the Project Monitor."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store

BUDGET_MAX = 1000000000
COST_MAX = 1000000
COST_MIN = 1
DEADLINE_MAX = 100000
PRIORITY_MAX = 5
UNITS_MAX = 100
TICK_MAX = 10000
RANK_MAX = 1000


def emit(text):
    print(text)


def fail(code):
    emit(code)
    return False


def cmd_init(state, tokens):
    if not parser.arity(tokens, 2):
        return fail("ERR ARG")
    budget = parser.parse_range(tokens[1], 0, BUDGET_MAX)
    if budget is None:
        return fail("ERR ARG")
    state.reset(budget)
    emit("OK INIT budget={0} tick=0".format(budget))
    return False


def cmd_add(state, tokens):
    if not parser.arity(tokens, 5):
        return fail("ERR ARG")
    if not parser.valid_id(tokens[1]):
        return fail("ERR ID")
    cost = parser.parse_range(tokens[2], COST_MIN, COST_MAX)
    deadline = parser.parse_range(tokens[3], 1, DEADLINE_MAX)
    priority = parser.parse_range(tokens[4], 1, PRIORITY_MAX)
    if cost is None or deadline is None or priority is None:
        return fail("ERR ARG")
    error = mutations.add_project(state, tokens[1], cost, deadline, priority)
    if error is not None:
        return fail(error)
    emit("OK ADD {0} cost={1} deadline={2} priority={3}".format(tokens[1], cost, deadline, priority))
    return False


def cmd_alloc(state, tokens):
    if not parser.arity(tokens, 3):
        return fail("ERR ARG")
    if not parser.valid_id(tokens[1]):
        return fail("ERR ID")
    units = parser.parse_range(tokens[2], 0, UNITS_MAX)
    if units is None:
        return fail("ERR ARG")
    error = mutations.alloc_project(state, tokens[1], units)
    if error is not None:
        return fail(error)
    emit("OK ALLOC {0} units={1}".format(tokens[1], units))
    return False


def cmd_tick(state, tokens):
    if not parser.arity(tokens, 2):
        return fail("ERR ARG")
    steps = parser.parse_range(tokens[1], 1, TICK_MAX)
    if steps is None:
        return fail("ERR ARG")
    if not state.initialized:
        return fail("ERR STATE")
    error = mutations.advance_ticks(state, steps)
    if error is not None:
        return fail(error)
    emit("OK TICK tick={0}".format(state.tick))
    return False


def cmd_drop(state, tokens):
    if not parser.arity(tokens, 2):
        return fail("ERR ARG")
    if not parser.valid_id(tokens[1]):
        return fail("ERR ID")
    proj = state.find(tokens[1])
    if proj is None:
        return fail("ERR NOENT")
    refund = proj["cost"]
    error = mutations.drop_project(state, tokens[1])
    if error is not None:
        return fail(error)
    emit("OK DROP {0} refund={1}".format(tokens[1], refund))
    return False


def cmd_undo(state, tokens):
    if not parser.arity(tokens, 1):
        return fail("ERR ARG")
    error = history.undo(state)
    if error is not None:
        return fail(error)
    emit("OK UNDO tick={0} projects={1}".format(state.tick, state.live_count()))
    return False


def cmd_rank(state, tokens):
    if not parser.arity(tokens, 2):
        return fail("ERR ARG")
    limit = parser.parse_range(tokens[1], 0, RANK_MAX)
    if limit is None:
        return fail("ERR ARG")
    rows = ranking.top_k(state, limit)
    emit("RANK {0} count={1}".format(limit, len(rows)))
    pos = 0
    for proj in rows:
        pos += 1
        emit(
            "{0} {1} score={2} progress={3} status={4}".format(
                pos,
                proj["id"],
                ranking.score_of(proj),
                proj["progress"],
                query.status_name(proj["status"]),
            )
        )
    return False


def cmd_stats(state, tokens):
    if not parser.arity(tokens, 1):
        return fail("ERR ARG")
    emit(analytics.stats_line(state))
    return False


def cmd_state(state, tokens):
    if not parser.arity(tokens, 2):
        return fail("ERR ARG")
    if not parser.valid_id(tokens[1]):
        return fail("ERR ID")
    proj = state.find(tokens[1])
    if proj is None:
        return fail("ERR NOENT")
    emit(
        "STATE {0} cost={1} deadline={2} priority={3} units={4} progress={5} spent={6} status={7}".format(
            proj["id"], proj["cost"], proj["deadline"], proj["priority"],
            proj["units"], proj["progress"], proj["spent"], query.status_name(proj["status"]),
        )
    )
    return False


HANDLERS = {
    "INIT": cmd_init,
    "ADD": cmd_add,
    "ALLOC": cmd_alloc,
    "TICK": cmd_tick,
    "DROP": cmd_drop,
    "UNDO": cmd_undo,
    "RANK": cmd_rank,
    "STATS": cmd_stats,
    "STATE": cmd_state,
}


def dispatch(state, tokens):
    """Route one token vector; returns True when the session must end."""
    word = tokens[0].upper()
    if word == "QUIT":
        return True
    if word == "EOF":
        return True
    handler = HANDLERS.get(word)
    if handler is None:
        return fail("ERR CMD")
    return handler(state, tokens)


def run(lines):
    """Consume the protocol stream line by line until quit or exhaustion."""
    state = store.State()
    for raw in lines:
        tokens = parser.tokenize(raw)
        if len(tokens) == 0:
            continue
        if dispatch(state, tokens):
            break
    return 0


def main():
    status = run(sys.stdin)
    sys.exit(status)


if __name__ == "__main__":
    main()
