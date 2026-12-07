"""Table-driven command router and stdin -> stdout protocol loop."""
import sys

from domain import (AMOUNT_MAX, DAY_MAX, DAY_MIN, HORIZON_MAX, HORIZON_MIN,
                    K_MAX, default_scope)
from lexer import (TokenError, decode_category, decode_int, decode_pair,
                   expect_arity, parse_verb, tokenize)
from journal import JournalLog
from metrics import render_leaderboard, render_report, summarize
from ops import OperationEngine, policy_lines
from registry import Registry
from search import filter_records, rank_categories, scan_days

SCOPE_NUMERIC = {"day_min": (DAY_MIN, DAY_MAX, "BAD_DAY"),
                 "day_max": (DAY_MIN, DAY_MAX, "BAD_DAY"),
                 "min_cents": (0, AMOUNT_MAX, "BAD_AMOUNT"),
                 "max_cents": (0, AMOUNT_MAX, "BAD_AMOUNT"),
                 "horizon": (HORIZON_MIN, HORIZON_MAX, "BAD_NUMBER")}


def parse_scope(args):
    """Decode REPORT key=value options into a normalized scope."""
    scope = default_scope()
    seen = set()
    for token in args:
        key, value = decode_pair(token)
        if key in seen or (key not in SCOPE_NUMERIC and key != "category"):
            raise TokenError("BAD_KEY")
        seen.add(key)
        if key == "category":
            scope["category"] = decode_category(value)
            continue
        low, high, code = SCOPE_NUMERIC[key]
        scope[key] = decode_int(value, low, high, code)
    if scope["day_min"] > scope["day_max"] or scope["min_cents"] > scope["max_cents"]:
        raise TokenError("BAD_RANGE")
    return scope


def build_report(registry, scope):
    """Compose REPORT lines from scoped aggregates and policy thresholds."""
    rows = filter_records(registry, scope)
    summary = summarize(rows)
    if scope["category"] is None:
        names = registry.categories()
    else:
        names = [scope["category"]]
    blocks = []
    budget_total = 0
    spent_total = 0
    for name in names:
        spent = 0
        for rec in rows:
            if rec.category == name:
                spent += rec.cents
        budget = registry.budget_of(name)
        budget_total += budget
        spent_total += spent
        blocks.extend(policy_lines(name, spent, budget))
    basis = scan_days(rows)
    projected = 0 if basis == 0 else summary["total"] * scope["horizon"] // basis
    rollup = {"spend": spent_total, "budget": budget_total,
              "remaining": max(0, budget_total - spent_total)}
    rollup["util"] = 0 if budget_total <= 0 else spent_total * 10000 // budget_total
    return render_report(scope, summary, blocks, len(names), rollup, basis, projected)


def dispatch(verb, tokens, engine, registry):
    """Route a parsed command to its handler, returning output lines."""
    if verb == "REGISTER":
        return engine.register(tokens)
    if verb == "UPDATE":
        return engine.update(tokens)
    if verb == "REMOVE":
        return engine.remove(tokens)
    if verb == "BUDGET":
        return engine.budget(tokens)
    if verb == "ROLLBACK":
        return engine.rollback(tokens)
    if verb == "REPORT":
        return build_report(registry, parse_scope(tokens[1:]))
    expect_arity(tokens, 2)
    k = decode_int(tokens[1], 1, K_MAX, "BAD_RANGE")
    rows, total, categories = rank_categories(registry, k)
    return render_leaderboard(rows, k, total, categories)


def run(stream):
    """Read commands until EOF or EXIT and stream canonical result lines."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in stream:
        tokens = tokenize(raw)
        if not tokens or tokens[0].startswith("#"):
            continue
        try:
            verb = parse_verb(tokens)
            if verb in ("EXIT", "QUIT"):
                break
            for line in dispatch(verb, tokens, engine, registry):
                print(line)
        except TokenError as err:
            print("ERR " + err.code)
        except Exception:
            print("ERR INTERNAL")
    return 0


def main():
    """Process entry point."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
