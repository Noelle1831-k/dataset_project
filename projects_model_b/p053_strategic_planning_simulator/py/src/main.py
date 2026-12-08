"""Command router and stdin/stdout loop for the strategic planner."""
import sys

from domain import plan_status, score_plan, valid_sector, valid_token
from lexer import LexError, decode_int, parse_args, parse_line
from metrics import render_score, render_state, score_rollup
from ops import OpsError, OperationEngine
from search import rank_plans


def required(args, keys):
    """Reject missing fields before values are decoded."""
    if set(args.keys()) != set(keys):
        raise LexError("ARG")


def parse_init(engine, args):
    required(args, ("name", "budget", "target"))
    name = args["name"]
    if not valid_token(name, 16):
        raise LexError("ARG")
    budget = decode_int(args["budget"], 0, 1000000)
    target = decode_int(args["target"], 1, 1000)
    return engine.init(name, budget, target)


def parse_register(engine, args):
    required(args, ("id", "sector", "priority", "cost"))
    pid = args["id"]
    sector = args["sector"]
    if not valid_token(pid, 12):
        raise LexError("ARG")
    if not valid_sector(sector):
        raise LexError("ARG")
    priority = decode_int(args["priority"], 1, 5)
    cost = decode_int(args["cost"], 1, 100000)
    return engine.register(pid, sector, priority, cost)


def parse_act(engine, args):
    required(args, ("id", "amount"))
    pid = args["id"]
    if not valid_token(pid, 12):
        raise LexError("ARG")
    amount = decode_int(args["amount"], 1, 1000000)
    return engine.act(pid, amount)


def parse_undo(engine, args):
    steps = 1
    if "steps" in args:
        steps = decode_int(args["steps"], 1, 1000)
    return engine.undo(steps)


def evaluate(engine, args):
    if not engine.initialized:
        raise OpsError("STATE")
    selected = engine.registry.ordered()
    if "id" in args:
        pid = args["id"]
        if not valid_token(pid, 12):
            raise LexError("ARG")
        plan = engine.registry.get(pid)
        if plan is None:
            raise OpsError("NOT_FOUND")
        selected = [plan]
    mean, middle, high = score_rollup(selected)
    done = sum(1 for plan in selected if plan_status(plan) == "complete")
    victory = 1 if engine.registry.completed_count() >= engine.target else 0
    lines = [f"EVAL count={len(selected)} done={done} target={engine.target} "
             f"victory={victory} mean={mean} median={middle} p90={high}"]
    ranked = sorted(selected, key=lambda plan: (-score_plan(plan), plan.pid))
    for plan in ranked:
        lines.append(render_score(plan))
    return lines


def query(engine, args):
    if not engine.initialized:
        raise OpsError("STATE")
    sector = args.get("sector")
    if sector is not None and not valid_sector(sector):
        raise LexError("ARG")
    minimum = decode_int(args["min_score"], 0, 10000) if "min_score" in args else 0
    mode = args.get("sort", "score")
    if mode not in ("score", "progress", "id"):
        raise LexError("ARG")
    limit = decode_int(args["top"], 1, 100) if "top" in args else 100
    matched, shown = rank_plans(engine.registry.ordered(), sector, minimum, mode, limit)
    lines = [f"QUERY matched={len(matched)} shown={len(shown)} sort={mode} top={limit}"]
    for index, plan in enumerate(shown, 1):
        lines.append(f"RESULT rank={index} id={plan.pid} score={score_plan(plan)} "
                     f"progress={plan.progress} status={plan_status(plan)}")
    return lines


def describe(engine, args):
    if args:
        raise LexError("ARG")
    if not engine.initialized:
        raise OpsError("STATE")
    lines = [f"STATE name={engine.name} turn={engine.turn} budget={engine.budget} "
             f"target={engine.target} plans={engine.registry.size()} "
             f"done={engine.registry.completed_count()}"]
    for plan in engine.registry.ordered():
        lines.append(render_state(plan))
    return lines


def dispatch(engine, command, parts):
    if command == "INIT":
        return [parse_init(engine, parse_args(parts, ("name", "budget", "target")))]
    if command == "REGISTER":
        return [parse_register(engine, parse_args(parts, ("id", "sector", "priority", "cost")))]
    if command == "ACT":
        return [parse_act(engine, parse_args(parts, ("id", "amount")))]
    if command == "UNDO":
        return [parse_undo(engine, parse_args(parts, ("steps",)))]
    if command == "EVAL":
        return evaluate(engine, parse_args(parts, ("id",)))
    if command == "QUERY":
        return query(engine, parse_args(parts, ("sector", "min_score", "sort", "top")))
    if command == "STATE":
        return describe(engine, parse_args(parts, ()))
    raise LexError("UNKNOWN")


def run(stream):
    engine = OperationEngine()
    for raw in stream:
        try:
            parsed = parse_line(raw)
            if parsed is None:
                continue
            command, parts = parsed
            if command in ("EXIT", "QUIT"):
                if parts:
                    raise LexError("ARG")
                return 0
            for line in dispatch(engine, command, parts):
                print(line)
        except (LexError, OpsError) as exc:
            print(f"ERR {exc.code}")
        except Exception:
            print("ERR SYNTAX")
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
