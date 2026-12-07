"""Command router and stdin-to-stdout session loop."""
import sys
import domain
import lexer
import metrics
import ops
import registry
import search
from domain import AppError
from journal import Journal
from ops import OperationEngine

ALLOWED = {
    "REGISTER": ("id", "dest", "days", "budget", "mode"),
    "UPDATE": ("id", "days", "budget"),
    "REMOVE": ("id",),
    "ROLLBACK": ("n",),
    "FILTER": lexer.FILTER_KEYS,
    "LEADERBOARD": ("top",),
    "REPORT": (),
}
DEFAULTS = {"sort": "id", "order": "asc", "top": "5"}


def build_state():
    reg = registry.Registry()
    log = Journal()
    return {"reg": reg, "log": log, "engine": OperationEngine(reg, log)}


def filter_params(pairs):
    """Decode FILTER arguments into typed predicates and ordering."""
    params = {}
    if "mode" in pairs:
        params["mode"] = domain.parse_mode(pairs["mode"])
    for key in ("min_days", "max_days"):
        if key in pairs:
            params[key] = lexer.decode_int(pairs[key], 0, domain.DAYS_MAX)
    if "min_score" in pairs:
        params["min_score"] = lexer.decode_int(pairs["min_score"], 0, domain.SCORE_CAP)
    limit = None
    if "limit" in pairs:
        limit = lexer.decode_int(pairs["limit"], 1, 100)
    sort_key = pairs.get("sort", DEFAULTS["sort"])
    lexer.decode_choice(sort_key, lexer.SORT_KEYS)
    order = pairs.get("order", DEFAULTS["order"])
    lexer.decode_choice(order, lexer.ORDERS)
    return params, sort_key, order, limit


def handle_register(state, pairs):
    trip = state["engine"].register(
        lexer.decode_word(lexer.require(pairs, "id"), domain.ID_MIN, domain.ID_MAX),
        lexer.decode_word(lexer.require(pairs, "dest"), domain.DEST_MIN, domain.DEST_MAX),
        lexer.decode_int(lexer.require(pairs, "days"), domain.DAYS_MIN, domain.DAYS_MAX),
        lexer.decode_int(lexer.require(pairs, "budget"), domain.BUDGET_MIN, domain.BUDGET_MAX),
        domain.parse_mode(lexer.require(pairs, "mode")),
    )
    return ["OK REGISTER id=%s mode=%s score=%d" % (trip.trip_id, trip.mode, trip.score)]


def handle_update(state, pairs):
    trip = state["engine"].update(
        lexer.require(pairs, "id"),
        lexer.decode_int(lexer.require(pairs, "days"), domain.DAYS_MIN, domain.DAYS_MAX),
        lexer.decode_int(lexer.require(pairs, "budget"), domain.BUDGET_MIN, domain.BUDGET_MAX),
    )
    return ["OK UPDATE id=%s days=%d budget=%d score=%d"
            % (trip.trip_id, trip.days, trip.budget, trip.score)]


def handle_filter(state, pairs):
    params, sort_key, order, limit = filter_params(pairs)
    rows = search.select(state["reg"], params, sort_key, order == "desc", limit)
    lines = ["RESULT count=%d" % len(rows)]
    lines.extend(metrics.render_row(trip) for trip in rows)
    return lines


def dispatch(state, tokens):
    """Return (output lines, stop flag) for one tokenized line."""
    name = lexer.command_of(tokens)
    if name in ("EXIT", "QUIT"):
        if len(tokens) > 1:
            raise AppError("SYNTAX")
        return [], True
    pairs = lexer.parse_pairs(tokens, ALLOWED[name])
    if name == "REGISTER":
        return handle_register(state, pairs), False
    if name == "UPDATE":
        return handle_update(state, pairs), False
    if name == "REMOVE":
        trip = state["engine"].remove(lexer.require(pairs, "id"))
        return ["OK REMOVE id=%s removed=1" % trip.trip_id], False
    if name == "ROLLBACK":
        count = state["engine"].rollback(lexer.decode_int(lexer.require(pairs, "n"), 1, 64))
        return ["OK ROLLBACK n=%d left=%d" % (count, state["log"].size())], False
    if name == "FILTER":
        return handle_filter(state, pairs), False
    if name == "LEADERBOARD":
        top = lexer.decode_int(pairs.get("top", DEFAULTS["top"]), 1, 100)
        rows = search.leaderboard(state["reg"], top)
        lines = ["BOARD count=%d" % len(rows)]
        for index, trip in enumerate(rows):
            lines.append("RANK pos=%d id=%s score=%d" % (index + 1, trip.trip_id, trip.score))
        return lines, False
    stats = metrics.summarize(state["reg"])
    return [metrics.render_report(stats)], False


def run(lines):
    state = build_state()
    for raw in lines:
        tokens = lexer.split_line(raw)
        if not tokens:
            continue
        try:
            output, stop = dispatch(state, tokens)
        except AppError as issue:
            output, stop = ["ERR %s" % issue.code], False
        for line in output:
            print(line)
        if stop:
            break


def main():
    run(sys.stdin.read().splitlines())
    return 0


if __name__ == "__main__":
    sys.exit(main())
