"""League Ruler command router and stdin/stdout execution loop."""

import sys

try:
    from .analytics import build_stats
    from .history import record, undo
    from .mutations import create_team, record_match, release_player, sign_player, update_player
    from .parser import MAX_INT, parse_uint, tokenize, valid_name, valid_role
    from .query import query_players, query_standings, query_team, query_top
    from .ranking import leader
    from .store import MAX_OPS, State, reset_runtime
except ImportError:
    from analytics import build_stats
    from history import record, undo
    from mutations import create_team, record_match, release_player, sign_player, update_player
    from parser import MAX_INT, parse_uint, tokenize, valid_name, valid_role
    from query import query_players, query_standings, query_team, query_top
    from ranking import leader
    from store import MAX_OPS, State, reset_runtime


def fail(code):
    print(f"ERR {code}")


def mutation_allowed(state, ops):
    if not state.initialized:
        fail("NO_INIT")
        return False
    if len(ops) >= MAX_OPS:
        fail("LIMIT")
        return False
    return True


def do_init(state, ops, tokens):
    if len(tokens) != 3:
        fail("ARG")
        return
    budget = parse_uint(tokens[1], MAX_INT)
    cap = parse_uint(tokens[2], MAX_INT)
    if budget is None or cap is None:
        fail("ARG")
        return
    state.budget = budget
    state.base_budget = budget
    state.wage_cap = cap
    state.initialized = True
    reset_runtime(state)
    ops.clear()
    print(f"OK INIT budget={budget} wage_cap={cap}")


def do_team(state, ops, tokens):
    if len(tokens) != 4:
        fail("ARG")
        return
    team_id = parse_uint(tokens[1], 999)
    market = parse_uint(tokens[3], 5)
    if team_id is None or market is None or market < 1 or not valid_name(tokens[2]):
        fail("ARG")
        return
    if not mutation_allowed(state, ops):
        return
    error = create_team(state, team_id, tokens[2], market)
    if error is not None:
        fail(error)
        return
    record(ops, ("TEAM", team_id, tokens[2], market))
    team = state.teams[team_id]
    print(f"OK TEAM id={team_id} name={tokens[2]} market={market} fanbase={team.fanbase}")


def do_sign(state, ops, tokens):
    if len(tokens) != 7:
        fail("ARG")
        return
    pid = parse_uint(tokens[1], 9999)
    tid = parse_uint(tokens[2], 999)
    rating = parse_uint(tokens[5], 100)
    salary = parse_uint(tokens[6], MAX_INT)
    if (pid is None or tid is None or rating is None or salary is None
            or rating < 1 or not valid_name(tokens[3]) or not valid_role(tokens[4])):
        fail("ARG")
        return
    if not mutation_allowed(state, ops):
        return
    error = sign_player(state, pid, tid, tokens[3], tokens[4], rating, salary)
    if error is not None:
        fail(error)
        return
    record(ops, ("SIGN", pid, tid, tokens[3], tokens[4], rating, salary))
    print(f"OK SIGN id={pid} team={tid} role={tokens[4]} rating={rating} "
          f"salary={salary} budget={state.budget} wage_bill={state.wage_bill}")


def do_match(state, ops, tokens):
    if len(tokens) != 5:
        fail("ARG")
        return
    home = parse_uint(tokens[1], 999)
    away = parse_uint(tokens[2], 999)
    hg = parse_uint(tokens[3], 99)
    ag = parse_uint(tokens[4], 99)
    if home is None or away is None or hg is None or ag is None:
        fail("ARG")
        return
    if not mutation_allowed(state, ops):
        return
    revenue_before = state.revenue
    error = record_match(state, home, away, hg, ag)
    if error is not None:
        fail(error)
        return
    record(ops, ("MATCH", home, away, hg, ag))
    revenue = state.revenue - revenue_before
    print(f"OK MATCH home={home} away={away} score={hg}-{ag} "
          f"revenue={revenue} budget={state.budget}")


def do_update(state, ops, tokens):
    if len(tokens) != 4:
        fail("ARG")
        return
    pid = parse_uint(tokens[1], 9999)
    rating = parse_uint(tokens[2], 100)
    salary = parse_uint(tokens[3], MAX_INT)
    if pid is None or rating is None or salary is None or rating < 1:
        fail("ARG")
        return
    if not mutation_allowed(state, ops):
        return
    error = update_player(state, pid, rating, salary)
    if error is not None:
        fail(error)
        return
    record(ops, ("UPDATE", pid, rating, salary))
    print(f"OK UPDATE id={pid} rating={rating} salary={salary} "
          f"budget={state.budget} wage_bill={state.wage_bill}")


def do_release(state, ops, tokens):
    if len(tokens) != 2:
        fail("ARG")
        return
    pid = parse_uint(tokens[1], 9999)
    if pid is None:
        fail("ARG")
        return
    if not mutation_allowed(state, ops):
        return
    error = release_player(state, pid)
    if error is not None:
        fail(error)
        return
    record(ops, ("RELEASE", pid))
    print(f"OK RELEASE id={pid} budget={state.budget} wage_bill={state.wage_bill}")


def do_undo(state, ops, tokens):
    if len(tokens) != 2:
        fail("ARG")
        return
    count = parse_uint(tokens[1], MAX_OPS)
    if count is None or count < 1:
        fail("ARG")
        return
    error = undo(state, ops, count)
    if error is not None:
        fail(error)
        return
    print(f"OK UNDO n={count} remaining={len(ops)} budget={state.budget}")


def do_query(state, ops, tokens):
    if not state.initialized:
        fail("NO_INIT")
        return
    if len(tokens) < 2:
        fail("ARG")
        return
    kind = tokens[1]
    if kind == "TEAM":
        if len(tokens) != 3:
            fail("ARG")
            return
        team_id = parse_uint(tokens[2], 999)
        if team_id is None:
            fail("ARG")
            return
        lines = query_team(state, team_id)
        if lines is None:
            fail("NOT_FOUND")
            return
        for line in lines:
            print(line)
        return
    if kind == "PLAYERS":
        if len(tokens) != 4:
            fail("ARG")
            return
        team_id = None
        if tokens[2] != "ALL":
            team_id = parse_uint(tokens[2], 999)
            if team_id is None:
                fail("ARG")
                return
            if team_id not in state.teams:
                fail("NOT_FOUND")
                return
        role = None
        if tokens[3] != "ALL":
            if not valid_role(tokens[3]):
                fail("ARG")
                return
            role = tokens[3]
        for line in query_players(state, team_id, role):
            print(line)
        return
    if kind == "STANDINGS":
        if len(tokens) != 2:
            fail("ARG")
            return
        for line in query_standings(state):
            print(line)
        return
    if kind == "TOP":
        if len(tokens) != 3:
            fail("ARG")
            return
        limit = parse_uint(tokens[2], 1000)
        if limit is None:
            fail("ARG")
            return
        for line in query_top(state, limit):
            print(line)
        return
    fail("ARG")


def do_stats(state, ops):
    if not state.initialized:
        fail("NO_INIT")
        return
    for line in build_stats(state):
        print(line)


def execute(tokens, state, ops):
    command = tokens[0]
    if command == "QUIT":
        if len(tokens) != 1:
            fail("ARG")
            return False
        return True
    if command == "INIT":
        do_init(state, ops, tokens)
    elif command == "TEAM":
        do_team(state, ops, tokens)
    elif command == "SIGN":
        do_sign(state, ops, tokens)
    elif command == "MATCH":
        do_match(state, ops, tokens)
    elif command == "UPDATE":
        do_update(state, ops, tokens)
    elif command == "RELEASE":
        do_release(state, ops, tokens)
    elif command == "UNDO":
        do_undo(state, ops, tokens)
    elif command == "QUERY":
        do_query(state, ops, tokens)
    elif command == "STATS":
        if len(tokens) != 1:
            fail("ARG")
        else:
            do_stats(state, ops)
    else:
        fail("SYNTAX")
    return False


def main():
    state = State()
    ops = []
    for raw_line in sys.stdin:
        tokens = tokenize(raw_line)
        if not tokens:
            continue
        if execute(tokens, state, ops):
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
