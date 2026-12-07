"""Shadow Strike stdin-to-stdout command router."""

import sys

import metrics
import search
from journal import JournalError
from lexer import ParseError, ensure_keys, optional_int, require_id, tokenize
from ops import OperationEngine, OperationError


def _format_deploy(kind, entity):
    if kind == "agent":
        return (
            f"OK DEPLOY agent={entity.agent_id} stealth={entity.stealth} "
            f"skill={entity.skill}"
        )
    return f"OK DEPLOY target={entity.target_id} guard={entity.guard} value={entity.value}"


def _handle_filter(engine, pairs):
    ensure_keys(pairs, {"kind", "status", "sort", "limit"})
    kind = require_id(pairs, "kind")
    if kind not in ("agents", "targets"):
        raise OperationError("ARG")
    status = pairs.get("status", "all")
    sort_key = pairs.get("sort", "id")
    limit = optional_int(pairs, "limit", 1, 50, 10)
    if engine.mission is None:
        raise OperationError("STATE")
    if kind == "agents":
        rows = search.filter_agents(engine.registry, status, sort_key, limit)
        lines = [f"FILTER kind=agents count={len(rows)}"]
        for agent in rows:
            lines.append(
                f"AGENT id={agent.agent_id} stealth={agent.stealth} "
                f"skill={agent.skill} strikes={agent.strikes} "
                f"detections={agent.detections} score={agent.score}"
            )
        return lines
    rows = search.filter_targets(engine.registry, status, sort_key, limit)
    lines = [f"FILTER kind=targets count={len(rows)}"]
    for target in rows:
        state = "active" if target.active else "eliminated"
        lines.append(
            f"TARGET id={target.target_id} guard={target.guard} "
            f"value={target.value} status={state}"
        )
    return lines


def _handle_report(engine, pairs):
    ensure_keys(pairs, {"section", "limit"})
    section = require_id(pairs, "section")
    limit = optional_int(pairs, "limit", 1, 50, 5)
    if engine.mission is None:
        raise OperationError("STATE")
    if section == "state":
        return [metrics.format_state(engine.registry, engine.mission)]
    if section == "metrics":
        return [metrics.format_metrics(engine.registry, engine.mission)]
    if section == "leaderboard":
        rows = search.leaderboard(engine.registry, limit)
        return metrics.format_leaderboard(rows)
    raise OperationError("ARG")


def dispatch(engine, command, pairs):
    """Route one already-tokenized command to its domain operation."""
    if command == "INIT":
        mission = engine.initialize(pairs)
        return [
            f"OK INIT mission={mission.mission_id} security={mission.security} "
            f"alert_limit={mission.alert_limit} turn_limit={mission.turn_limit}"
        ]
    if command == "DEPLOY":
        kind, entity = engine.deploy(pairs)
        return [_format_deploy(kind, entity)]
    if command == "STRIKE":
        result = engine.strike(pairs)
        return [
            f"OK STRIKE agent={result['agent']} target={result['target']} "
            f"result={result['result']} silent={result['silent']} "
            f"points={result['points']} alert={result['alert']} "
            f"turn={result['turn']} status={result['status']}"
        ]
    if command == "FILTER":
        return _handle_filter(engine, pairs)
    if command == "REPORT":
        return _handle_report(engine, pairs)
    if command == "ROLLBACK":
        ensure_keys(pairs, {"steps"})
        steps = optional_int(pairs, "steps", 1, 64, 1)
        reverted, mission = engine.rollback(steps)
        return [
            f"OK ROLLBACK steps={steps} reverted={reverted} "
            f"alert={mission.alert} turn={mission.turn} "
            f"score={engine.registry.total_score()} status={mission.status}"
        ]
    raise OperationError("UNKNOWN_COMMAND")


def run():
    """Consume standard input forever until EOF or an explicit exit command."""
    engine = OperationEngine()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            command, pairs = tokenize(line)
            if command in ("EXIT", "QUIT"):
                if pairs:
                    raise ParseError("SYNTAX")
                return 0
            for output in dispatch(engine, command, pairs):
                print(output)
        except ParseError as err:
            print(f"ERR {err.code}")
        except (OperationError, JournalError) as err:
            print(f"ERR {err.code}")
        except Exception:
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
