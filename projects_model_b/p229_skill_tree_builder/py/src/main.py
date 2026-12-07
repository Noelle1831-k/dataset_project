"""Command router and deterministic stdin-to-stdout loop."""

import sys

from domain import score_of
from journal import Journal
from lexer import decode_pair, parse_id, parse_int, parse_state, tokenize
from metrics import calculate_report, render_node, render_report
from ops import E_NOT_FOUND, E_RANGE, E_STATE, E_SYNTAX, OperationEngine
from search import filter_nodes, top_nodes


def emit(text):
    print(text)


def fail(code):
    emit("ERR " + code)


def require_ready(engine):
    if not engine.initialized:
        fail(E_STATE)
        return False
    return True


def handle_init(args, engine, journal):
    if len(args) != 1:
        return fail(E_SYNTAX)
    budget = parse_int(args[0], 0, 1000000)
    if budget is None:
        return fail(E_RANGE)
    engine.init(budget)
    journal.reset(engine)
    emit(f"OK INIT budget={budget}")


def handle_node(args, engine, journal):
    if len(args) != 5:
        return fail(E_SYNTAX)
    skill_id = parse_id(args[0])
    tier = parse_int(args[1], 1, 5)
    cost = parse_int(args[2], 1, 999)
    max_rank = parse_int(args[3], 1, 9)
    raw_prereq = args[4]
    prereq = None if raw_prereq in ("NONE", "-") else parse_id(raw_prereq)
    if skill_id is None:
        return fail(E_SYNTAX)
    if prereq is None and raw_prereq not in ("NONE", "-"):
        return fail(E_SYNTAX)
    if tier is None or cost is None or max_rank is None:
        return fail(E_RANGE)
    ok, code = engine.register_node(skill_id, tier, cost, max_rank, prereq)
    if not ok:
        return fail(code)
    journal.record(engine)
    emit(
        f"OK NODE id={skill_id} tier={tier} cost={cost} max={max_rank} "
        f"prereq={prereq if prereq is not None else 'NONE'}"
    )


def handle_rank_change(args, engine, journal, learning):
    if len(args) != 2:
        return fail(E_SYNTAX)
    skill_id = parse_id(args[0])
    ranks = parse_int(args[1], 1, 9)
    if skill_id is None:
        return fail(E_SYNTAX)
    if ranks is None:
        return fail(E_RANGE)
    ok, code = engine.learn(skill_id, ranks) if learning else engine.unlearn(skill_id, ranks)
    if not ok:
        return fail(code)
    journal.record(engine)
    node = engine.registry.find(skill_id)
    word = "LEARN" if learning else "UNLEARN"
    emit(
        f"OK {word} id={skill_id} ranks={ranks} total={node.ranks} "
        f"spent={engine.registry.spent_points()} left={engine.remaining()}"
    )


def handle_query(args, engine):
    if len(args) == 2 and args[0] == "NODE":
        skill_id = parse_id(args[1])
        if skill_id is None:
            return fail(E_SYNTAX)
        node = engine.registry.find(skill_id)
        if node is None:
            return fail(E_NOT_FOUND)
        emit("OK " + render_node(node, engine.node_status(node), engine.missing_ranks(node)))
        return
    if len(args) == 2 and args[0] == "TOP":
        limit = parse_int(args[1], 1, 1000)
        if limit is None:
            return fail(E_RANGE)
        ranked = top_nodes(engine, limit)
        emit(f"OK TOP count={len(ranked)} k={limit}")
        for pos, node in enumerate(ranked, 1):
            emit(
                f"RANK pos={pos} id={node.skill_id} score={score_of(node)} "
                f"ranks={node.ranks} tier={node.tier} cost={node.cost}"
            )
        return
    if len(args) == 3 and args[0] == "FILTER":
        tier_raw = decode_pair(args[1], "tier")
        state_raw = decode_pair(args[2], "state")
        if tier_raw is None or state_raw is None:
            tier_raw = decode_pair(args[2], "tier")
            state_raw = decode_pair(args[1], "state")
        if tier_raw is None or state_raw is None:
            return fail(E_SYNTAX)
        tier = None if tier_raw == "all" else parse_int(tier_raw, 1, 5)
        state = parse_state(state_raw)
        if tier is None and tier_raw != "all":
            return fail(E_RANGE)
        if state is None:
            return fail(E_SYNTAX)
        selected = filter_nodes(engine, tier, state)
        emit(f"OK FILTER count={len(selected)} tier={tier_raw} state={state}")
        for node in selected:
            emit(
                f"ITEM id={node.skill_id} tier={node.tier} cost={node.cost} "
                f"max={node.max_rank} ranks={node.ranks} "
                f"status={engine.node_status(node)} score={score_of(node)}"
            )
        return
    fail(E_SYNTAX)


def handle_rollback(args, engine, journal):
    if len(args) != 1:
        return fail(E_SYNTAX)
    steps = parse_int(args[0], 1, 100000)
    if steps is None:
        return fail(E_RANGE)
    guard = journal.guard()
    if guard is not None:
        return fail(guard)
    ok, code = journal.rollback(engine, steps)
    if not ok:
        return fail(code)
    emit(
        f"OK ROLLBACK steps={steps} nodes={engine.registry.total_nodes()} "
        f"spent={engine.registry.spent_points()} left={engine.remaining()}"
    )


def dispatch(tokens, engine, journal):
    command = tokens[0]
    if command in ("EXIT", "QUIT"):
        if len(tokens) != 1:
            fail(E_SYNTAX)
            return False
        return True
    if command == "INIT":
        handle_init(tokens[1:], engine, journal)
        return False
    known = {"NODE", "LEARN", "UNLEARN", "ROLLBACK", "QUERY", "REPORT"}
    if command not in known:
        fail("E_COMMAND")
        return False
    if not require_ready(engine):
        return False
    if command == "NODE":
        handle_node(tokens[1:], engine, journal)
    elif command == "LEARN":
        handle_rank_change(tokens[1:], engine, journal, True)
    elif command == "UNLEARN":
        handle_rank_change(tokens[1:], engine, journal, False)
    elif command == "ROLLBACK":
        handle_rollback(tokens[1:], engine, journal)
    elif command == "QUERY":
        handle_query(tokens[1:], engine)
    elif command == "REPORT":
        if len(tokens) != 1:
            fail(E_SYNTAX)
        else:
            emit("OK " + render_report(calculate_report(engine)))
    return False


def main():
    """Consume lines until EOF, EXIT, or QUIT."""
    engine = OperationEngine()
    journal = Journal()
    for raw_line in sys.stdin:
        tokens = tokenize(raw_line)
        if not tokens:
            continue
        if dispatch(tokens, engine, journal):
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
