"""StaffMaster stdin/stdout router and strict argument validation."""
import sys
import lexer
import domain
from ops import OperationEngine

FILTER_KEYS = {"role", "min_skill", "max_salary", "max_load", "min_perf"}


def _num(token, key, low, high):
    return lexer.as_int(token.kv.get(key), low, high)


def _report(engine, token):
    if not lexer.only_keys(token, {"mode", "id", "role", "min_skill", "max_salary",
                                   "max_load", "min_perf", "top", "metric"}):
        return {"ok": False, "code": "SYNTAX"}
    if "mode" not in token.kv:
        return {"ok": False, "code": "ARG"}
    mode = token.kv["mode"]
    extra = set(token.keys) - {"mode"}
    if mode == "summary" and extra:
        return {"ok": False, "code": "SYNTAX"}
    if mode == "summary":
        return engine.report("summary", {})
    if mode == "employee":
        if extra != {"id"}:
            return {"ok": False, "code": "ARG"}
        eid = lexer.as_id(token.kv.get("id"))
        if eid is None:
            return {"ok": False, "code": "ARG"}
        return engine.report("employee", {"id": eid})
    if mode == "filter":
        params = {}
        if "role" in token.kv:
            params["role"] = lexer.as_role(token.kv["role"])
            if params["role"] is None:
                return {"ok": False, "code": "ARG"}
        for key, low, high in (("min_skill", 0, 100), ("max_salary", 10, 1000),
                               ("max_load", 0, 100), ("min_perf", 0, 100)):
            if key in token.kv:
                params[key] = _num(token, key, low, high)
                if params[key] is None:
                    return {"ok": False, "code": "RANGE"}
        return engine.report("filter", params)
    if mode == "leader":
        if not extra or extra > {"top", "metric"}:
            return {"ok": False, "code": "ARG"}
        params = {"top": _num(token, "top", 1, 20) if "top" in token.kv else 5,
                  "metric": token.kv.get("metric", "skill")}
        if params["top"] is None:
            return {"ok": False, "code": "RANGE"}
        if params["metric"] not in domain.METRICS:
            return {"ok": False, "code": "ARG"}
        return engine.report("leader", params)
    return {"ok": False, "code": "ARG"}


def dispatch(engine, token):
    cmd = token.command
    if cmd == "INIT":
        if not lexer.only_keys(token, {"budget", "capacity"}) or not lexer.require_keys(token, ("budget", "capacity")):
            return {"ok": False, "code": "SYNTAX" if not lexer.only_keys(token, {"budget", "capacity"}) else "ARG"}
        budget, capacity = _num(token, "budget", 100, 999999), _num(token, "capacity", 1, 500)
        if budget is None or capacity is None:
            return {"ok": False, "code": "RANGE"}
        return engine.initialize(budget, capacity)
    if cmd == "HIRE":
        allowed = {"id", "role", "skill", "salary"}
        if not lexer.only_keys(token, allowed):
            return {"ok": False, "code": "SYNTAX"}
        if not lexer.require_keys(token, ("id", "role", "skill", "salary")):
            return {"ok": False, "code": "ARG"}
        eid, role = lexer.as_id(token.kv["id"]), lexer.as_role(token.kv["role"])
        if eid is None or role is None:
            return {"ok": False, "code": "ARG"}
        skill, salary = _num(token, "skill", 0, 100), _num(token, "salary", 10, 1000)
        if skill is None or salary is None:
            return {"ok": False, "code": "RANGE"}
        return engine.hire(eid, role, skill, salary)
    if cmd == "TRAIN":
        if not lexer.only_keys(token, {"id", "points"}) or not lexer.require_keys(token, ("id", "points")):
            return {"ok": False, "code": "SYNTAX" if not lexer.only_keys(token, {"id", "points"}) else "ARG"}
        eid, points = lexer.as_id(token.kv["id"]), _num(token, "points", 1, 20)
        if eid is None or points is None:
            return {"ok": False, "code": "ARG" if eid is None else "RANGE"}
        return engine.train(eid, points)
    if cmd == "ASSIGN":
        if not lexer.only_keys(token, {"id", "task", "load"}) or not lexer.require_keys(token, ("id", "task", "load")):
            return {"ok": False, "code": "SYNTAX" if not lexer.only_keys(token, {"id", "task", "load"}) else "ARG"}
        eid, task, load = lexer.as_id(token.kv["id"]), lexer.as_task(token.kv["task"]), _num(token, "load", 0, 100)
        if eid is None or task is None or load is None:
            return {"ok": False, "code": "ARG" if eid is None or task is None else "RANGE"}
        return engine.assign(eid, task, load)
    if cmd == "REVIEW":
        if not lexer.only_keys(token, {"id", "rating"}) or not lexer.require_keys(token, ("id", "rating")):
            return {"ok": False, "code": "SYNTAX" if not lexer.only_keys(token, {"id", "rating"}) else "ARG"}
        eid, rating = lexer.as_id(token.kv["id"]), _num(token, "rating", 0, 100)
        if eid is None or rating is None:
            return {"ok": False, "code": "ARG" if eid is None else "RANGE"}
        return engine.review(eid, rating)
    if cmd == "ROLLBACK":
        if not lexer.only_keys(token, {"steps"}) or not lexer.require_keys(token, ("steps",)):
            return {"ok": False, "code": "SYNTAX" if not lexer.only_keys(token, {"steps"}) else "ARG"}
        steps = _num(token, "steps", 1, 50)
        return engine.rollback(steps) if steps is not None else {"ok": False, "code": "RANGE"}
    if cmd == "REPORT":
        return _report(engine, token)
    return {"ok": False, "code": "SYNTAX"}


def run():
    engine = OperationEngine()
    for raw in sys.stdin:
        parsed = lexer.split_line(raw)
        if parsed is None:
            continue
        if isinstance(parsed, str):
            print(parsed)
            continue
        if parsed.command == "EXIT":
            if parsed.keys:
                print("ERR SYNTAX")
            break
        result = dispatch(engine, parsed)
        if result["ok"]:
            for line in result["lines"]:
                print(line)
        else:
            print("ERR " + result["code"])
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
