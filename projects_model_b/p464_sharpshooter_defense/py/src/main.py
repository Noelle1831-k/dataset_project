"""Line-oriented command router and stdin-to-stdout CLI loop."""
import sys

import lexer
import metrics
import search
from journal import Journal
from ops import OperationEngine
from registry import Registry

SNIPER_SORTS = {"id", "score", "kills", "ammo"}
ENEMY_SORTS = {"id", "hp", "progress", "lane"}


def report_command(tokens, registry):
    """Validate a REPORT variant and dispatch to search or statistics."""
    if not registry.inited:
        return ["ERR NOT_INIT"]
    if len(tokens) < 2:
        return ["ERR SYNTAX"]
    mode = tokens[1]
    if mode == "SUMMARY":
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        return [metrics.format_summary(metrics.build_summary(registry))]
    if mode == "RANK":
        if len(tokens) != 3:
            return ["ERR SYNTAX"]
        ok_top, topk, _ = lexer.parse_int(tokens[2], 1, 50)
        if not ok_top:
            return ["ERR BAD_ARG"]
        rows = search.rank_snipers(registry, topk)
        return [f"REPORT RANK count={len(rows)} {metrics.format_rank(rows)}"]
    if mode != "FILTER":
        return ["ERR UNKNOWN_CMD"]
    if len(tokens) != 7:
        return ["ERR SYNTAX"]
    role = tokens[2]
    if role not in ("SNIPER", "ENEMY"):
        return ["ERR BAD_ROLE"]
    ok_lane, lane, _ = lexer.parse_int(tokens[3], 0, 5)
    ok_min, minimum, _ = lexer.parse_int(tokens[4], 0, 100000)
    if not ok_lane or not ok_min:
        return ["ERR BAD_ARG"]
    sort_key = tokens[5]
    allowed = SNIPER_SORTS if role == "SNIPER" else ENEMY_SORTS
    if sort_key not in allowed:
        return ["ERR BAD_SORT"]
    ok_limit, limit, _ = lexer.parse_int(tokens[6], 1, 50)
    if not ok_limit:
        return ["ERR BAD_ARG"]
    if role == "SNIPER":
        rows = search.filter_snipers(registry, lane, minimum, sort_key, limit)
        rendered = metrics.format_sniper_rows(rows)
    else:
        rows = search.filter_enemies(registry, lane, minimum, sort_key, limit)
        rendered = metrics.format_enemy_rows(rows)
    return [f"REPORT FILTER role={role} count={len(rows)} {rendered}"]


def handle_line(line, engine, registry):
    """Route one non-blank line and return output lines plus stop flag."""
    tokens = lexer.split_tokens(line)
    if not tokens:
        return [], False
    command = tokens[0]
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "INIT":
        return [engine.initialize(tokens)], False
    if command == "REGISTER":
        return [engine.register(tokens)], False
    if command == "SPAWN":
        return [engine.spawn(tokens)], False
    if command == "ENGAGE":
        return [engine.engage(tokens)], False
    if command == "STEP":
        return [engine.step(tokens)], False
    if command == "ROLLBACK":
        return [engine.rollback(tokens)], False
    if command == "REPORT":
        return report_command(tokens, registry), False
    return ["ERR UNKNOWN_CMD"], False


def main():
    """Consume the complete protocol stream until EOF or an exit command."""
    registry = Registry()
    journal = Journal()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        lines, stop = handle_line(raw, engine, registry)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
