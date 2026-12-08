"""Table-driven stdin/stdout command router for the party balancer."""

import sys

import metrics
import search
from domain import MAX_BUDGET, is_role
from journal import JournalLog
from lexer import command_of, decode_int, split_line, token_count
from ops import OperationEngine
from registry import Registry


def dispatch(tokens, registry, engine):
    """Route one tokenized command and return output lines."""
    command = command_of(tokens)
    if command == "REGISTER":
        return engine.register(tokens)
    if command == "UPDATE":
        return engine.update(tokens)
    if command == "REMOVE":
        return engine.remove(tokens)
    if command == "ROLLBACK":
        return engine.rollback(tokens)
    if command == "FILTER":
        return run_filter(tokens, registry)
    if command == "LEADERBOARD":
        return run_leaderboard(tokens, registry)
    if command == "RECOMMEND":
        return run_recommend(tokens, registry)
    if command == "REPORT":
        if not token_count(tokens, 1):
            return ["ERR SYNTAX"]
        return [metrics.render_report(registry)]
    return ["ERR SYNTAX"]


def run_filter(tokens, registry):
    """Validate and execute the FILTER command."""
    if not token_count(tokens, 4):
        return ["ERR SYNTAX"]
    role, raw_power, raw_cost = tokens[1], tokens[2], tokens[3]
    if role != "ALL" and not is_role(role):
        return ["ERR BAD_ARG"]
    min_power = decode_int(raw_power, 0, 100)
    max_cost = decode_int(raw_cost, 0, 999)
    if min_power is None or max_cost is None:
        return ["ERR BAD_ARG"]
    return metrics.render_filter(search.filter_entries(registry, role, min_power, max_cost))


def run_leaderboard(tokens, registry):
    """Validate and execute the LEADERBOARD command."""
    if not token_count(tokens, 2):
        return ["ERR SYNTAX"]
    limit = decode_int(tokens[1], 1, 1000)
    if limit is None:
        return ["ERR BAD_ARG"]
    return metrics.render_leaderboard(search.leaderboard_entries(registry, limit))


def run_recommend(tokens, registry):
    """Validate and execute the RECOMMEND command."""
    if not token_count(tokens, 2):
        return ["ERR SYNTAX"]
    budget = decode_int(tokens[1], 1, MAX_BUDGET)
    if budget is None:
        return ["ERR BAD_ARG"]
    return metrics.render_recommendation(search.recommend_party(registry, budget))


def main():
    """Read commands until EOF or an explicit exit control token."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        tokens = split_line(raw)
        if not tokens:
            continue
        if command_of(tokens) in ("EXIT", "QUIT"):
            if len(tokens) != 1:
                print("ERR SYNTAX")
                continue
            break
        for line in dispatch(tokens, registry, engine):
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
